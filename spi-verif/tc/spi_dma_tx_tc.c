/*
 * TC: SPI0 Master TX via DMA1 Channel 3
 *
 * Scenario:
 *   - SPI0 configured as Master, CPOL=0, CPHA=0, 8-bit, MSB-first
 *   - Baud rate prescaler = /4 (BR[2:0] = 001)
 *   - DMA1 Channel 3 configured for memory-to-peripheral, 8-bit,
 *     memory increment, direction = read-from-memory
 *   - Transfer 8 bytes from tx_buf[] to SPI0_DR
 *
 * Pass criteria:
 *   - DMA1 Channel 3 Transfer Complete flag set
 *   - SPI0 BSY clears after last byte shifted out
 *
 * This test case uses "atoms" for common register sequences but
 * remains a flat, branch-free flow. Every atom is static inline —
 * the compiled binary is identical to hand-expanded register writes.
 */

#include "io.h"
#include "spi_regs.h"
#include "dma_regs.h"
#include "spi_atoms.h"
#include "dma_atoms.h"

/* TX data lives in a known SRAM region for wave inspection */
static const uint8_t tx_buf[8] __attribute__((aligned(4))) = {
    0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7
};

void main(void)
{
    /* ============================================================
     * Step 1: Configure SPI0 CR1 (SPE=0 during config)
     *   Master | BR=/4 | CPOL=0 | CPHA=0 | 8-bit | MSB-first
     *   SSM=1 | SSI=1  (software NSS management, keep NSS high)
     * ============================================================ */
    uint32_t cr1 = BIT(SPI_CR1_MSTR)
                 | (1u << SPI_CR1_BR_SHIFT)   /* /4 */
                 | BIT(SPI_CR1_SSM)
                 | BIT(SPI_CR1_SSI);
    spi0_cr1_write(cr1);

    /* ============================================================
     * Step 2: Enable TX DMA request in SPI0 CR2
     * ============================================================ */
    REG_WR(SPI0_CR2, BIT(SPI_CR2_TXDMAEN));

    /* ============================================================
     * Step 3: Configure DMA1 Channel 3 (SPI0_TX)
     *   DIR=1 (mem-to-periph) | MINC=1 | PSIZE=00(8b) | MSIZE=00(8b)
     *   TCIE=1 (optional, for flag-based completion check)
     * ============================================================ */
    uint32_t ccr = BIT(DMA_CCR_DIR)      /* read from memory */
                 | BIT(DMA_CCR_MINC)     /* memory increment */
                 | BIT(DMA_CCR_TCIE);    /* TC interrupt flag enable */

    dma1_ch3_setup(ccr, SPI0_DR, (uint32_t)(uintptr_t)tx_buf, 8);

    /* ============================================================
     * Step 4: Enable SPI0 (SPE=1) — must be before DMA EN so that
     *         the first TXE event can trigger the DMA immediately.
     * ============================================================ */
    spi0_enable();

    /* ============================================================
     * Step 5: Enable DMA channel — transfer begins
     * ============================================================ */
    dma1_ch3_enable();

    /* ============================================================
     * Step 6: Wait for DMA Transfer Complete
     * ============================================================ */
    dma1_ch3_wait_tc();

    /* ============================================================
     * Step 7: Wait for SPI BSY=0 (last byte fully shifted out)
     * ============================================================ */
    WAIT_BIT_CLR(SPI0_SR, BIT(SPI_SR_BSY));

    /* ============================================================
     * Step 8: Cleanup — disable SPI, clear DMA flags
     * ============================================================ */
    spi0_disable();
    dma1_ch3_clear_flags();

    /* ---------- TEST PASS ---------- */
    /* Simulation environment hooks here (e.g. write to pass-mailbox) */
}
