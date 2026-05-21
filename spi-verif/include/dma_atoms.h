/*
 * DMA verification atoms.
 *
 * Same rules as spi_atoms.h:
 *   - static inline only
 *   - literal parameters (pre-computed register values)
 *   - no if/switch, no state, no globals
 *   - one atom = one fixed register sequence
 */
#pragma once

#include <stdint.h>
#include "io.h"
#include "dma_regs.h"

/* ----------------------------------------------------------------
 * Channel 3 — typically mapped to SPI0 TX
 * ---------------------------------------------------------------- */

/*
 * Configure DMA1 Channel 3 for memory-to-peripheral transfer.
 *   ccr_val : fully pre-computed CCR value (without EN bit)
 *   paddr   : peripheral data register address (e.g. SPI0_DR)
 *   maddr   : source buffer address in memory
 *   count   : number of data items to transfer
 */
static inline void dma1_ch3_setup(uint32_t ccr_val,
                                  uint32_t paddr,
                                  uint32_t maddr,
                                  uint32_t count)
{
    REG_WR(DMA1_CH3_CCR, 0);           /* ensure channel disabled */
    REG_WR(DMA1_CH3_CNDTR, count);
    REG_WR(DMA1_CH3_CPAR, paddr);
    REG_WR(DMA1_CH3_CMAR, maddr);
    REG_WR(DMA1_CH3_CCR, ccr_val);     /* configure, still EN=0 */
}

/* Set EN bit to start the transfer. */
static inline void dma1_ch3_enable(void)
{
    REG_RMW_SET(DMA1_CH3_CCR, BIT(DMA_CCR_EN));
}

/* Wait for Transfer Complete flag on channel 3. */
static inline void dma1_ch3_wait_tc(void)
{
    WAIT_BIT_SET(DMA1_ISR, DMA_ISR_TCIF(3));
}

/* Clear all flags for channel 3. */
static inline void dma1_ch3_clear_flags(void)
{
    REG_WR(DMA1_IFCR, DMA_IFCR_CGIF(3));
}

/* ----------------------------------------------------------------
 * Channel 2 — typically mapped to SPI0 RX
 * ---------------------------------------------------------------- */

static inline void dma1_ch2_setup(uint32_t ccr_val,
                                  uint32_t paddr,
                                  uint32_t maddr,
                                  uint32_t count)
{
    REG_WR(DMA1_CH2_CCR, 0);
    REG_WR(DMA1_CH2_CNDTR, count);
    REG_WR(DMA1_CH2_CPAR, paddr);
    REG_WR(DMA1_CH2_CMAR, maddr);
    REG_WR(DMA1_CH2_CCR, ccr_val);
}

static inline void dma1_ch2_enable(void)
{
    REG_RMW_SET(DMA1_CH2_CCR, BIT(DMA_CCR_EN));
}

static inline void dma1_ch2_wait_tc(void)
{
    WAIT_BIT_SET(DMA1_ISR, DMA_ISR_TCIF(2));
}

static inline void dma1_ch2_clear_flags(void)
{
    REG_WR(DMA1_IFCR, DMA_IFCR_CGIF(2));
}
