/*
 * TC: SPI0 Master Full-Duplex TX+RX via DMA
 *
 * Scenario:
 *   - SPI0 Master, CPOL=1, CPHA=1, 8-bit, MSB-first, BR=/8
 *   - DMA1 Channel 3: memory → SPI0_DR (TX), 4 bytes
 *   - DMA1 Channel 2: SPI0_DR → memory (RX), 4 bytes
 *   - Full-duplex: TX drives clock, RX captures simultaneously
 *
 * Pass criteria:
 *   - Both DMA channels hit Transfer Complete
 *   - SPI BSY clears
 *   - rx_buf[] matches expected values from slave (checked externally
 *     via waveform or scoreboard — not in this C code)
 *
 * Notes:
 *   In full-duplex SPI master mode, RX DMA is set up FIRST so it's
 *   ready before the first byte arrives; then TX DMA starts clocking.
 */

#include "io.h"
#include "spi_regs.h"
#include "dma_regs.h"
#include "spi_atoms.h"
#include "dma_atoms.h"

/* TX data */
static const uint8_t tx_buf[4] __attribute__((aligned(4))) = {
    0x55, 0xAA, 0x0F, 0xF0
};

/* RX destination — placed at known address for wave inspection */
static uint8_t rx_buf[4] __attribute__((aligned(4)));

void main(void)
{
    /* ============================================================
     * Step 1: Configure SPI0 CR1 (SPE=0)
     *   Master | CPOL=1 | CPHA=1 | BR=/8 (010) | SSM=1 | SSI=1
     * ============================================================ */
    uint32_t cr1 = BIT(SPI_CR1_MSTR)
                 | BIT(SPI_CR1_CPOL)
                 | BIT(SPI_CR1_CPHA)
                 | (2u << SPI_CR1_BR_SHIFT)  /* /8 */
                 | BIT(SPI_CR1_SSM)
                 | BIT(SPI_CR1_SSI);
    spi0_cr1_write(cr1);

    /* ============================================================
     * Step 2: Enable both TX and RX DMA requests in SPI0 CR2
     * ============================================================ */
    REG_WR(SPI0_CR2, BIT(SPI_CR2_TXDMAEN) | BIT(SPI_CR2_RXDMAEN));

    /* ============================================================
     * Step 3: Configure DMA1 Channel 2 (SPI0_RX)
     *   DIR=0 (periph-to-mem) | MINC=1 | PSIZE=8b | MSIZE=8b | TCIE
     *   NOTE: set up RX channel FIRST so it's armed before clocking.
     * ============================================================ */
    uint32_t ccr_rx = BIT(DMA_CCR_MINC)
                    | BIT(DMA_CCR_TCIE);
    /* DIR=0 is the default (read from peripheral) — no bit to set */

    dma1_ch2_setup(ccr_rx, SPI0_DR, (uint32_t)(uintptr_t)rx_buf, 4);

    /* ============================================================
     * Step 4: Configure DMA1 Channel 3 (SPI0_TX)
     *   DIR=1 (mem-to-periph) | MINC=1 | TCIE
     * ============================================================ */
    uint32_t ccr_tx = BIT(DMA_CCR_DIR)
                    | BIT(DMA_CCR_MINC)
                    | BIT(DMA_CCR_TCIE);

    dma1_ch3_setup(ccr_tx, SPI0_DR, (uint32_t)(uintptr_t)tx_buf, 4);

    /* ============================================================
     * Step 5: Enable SPI0 (SPE=1)
     * ============================================================ */
    spi0_enable();

    /* ============================================================
     * Step 6: Enable RX DMA channel first, then TX DMA channel.
     *   This ensures the RX side is ready before TX starts clocking.
     * ============================================================ */
    dma1_ch2_enable();
    dma1_ch3_enable();

    /* ============================================================
     * Step 7: Wait for both channels to complete
     * ============================================================ */
    dma1_ch3_wait_tc();  /* TX done */
    dma1_ch2_wait_tc();  /* RX done */

    /* ============================================================
     * Step 8: Wait for SPI BSY=0
     * ============================================================ */
    WAIT_BIT_CLR(SPI0_SR, BIT(SPI_SR_BSY));

    /* ============================================================
     * Step 9: Cleanup
     * ============================================================ */
    spi0_disable();
    dma1_ch3_clear_flags();
    dma1_ch2_clear_flags();

    /* ---------- TEST PASS ---------- */
    /* rx_buf[] now contains received data — validated externally
     * by the testbench scoreboard or waveform checker. */
}
