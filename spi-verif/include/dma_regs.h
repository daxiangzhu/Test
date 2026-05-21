/*
 * DMA1 register map and bit definitions (illustrative, STM32-like).
 *
 * Covers Channel 3 (SPI0_TX) and Channel 2 (SPI0_RX) as typical
 * mapping. Adjust channel numbers per your actual SoC design.
 */
#pragma once

#include <stdint.h>

/* ---- Base ---- */
#define DMA1_BASE              0x40020000u

/* ---- Global registers ---- */
#define DMA1_ISR               (DMA1_BASE + 0x00u)
#define DMA1_IFCR              (DMA1_BASE + 0x04u)

/* ---- Per-channel register stride = 0x14 ---- */
#define DMA1_CH_OFFSET(ch)     (0x08u + ((ch) - 1u) * 0x14u)

/* Channel 3 — SPI0 TX */
#define DMA1_CH3_CCR           (DMA1_BASE + DMA1_CH_OFFSET(3) + 0x00u)
#define DMA1_CH3_CNDTR         (DMA1_BASE + DMA1_CH_OFFSET(3) + 0x04u)
#define DMA1_CH3_CPAR          (DMA1_BASE + DMA1_CH_OFFSET(3) + 0x08u)
#define DMA1_CH3_CMAR          (DMA1_BASE + DMA1_CH_OFFSET(3) + 0x0Cu)

/* Channel 2 — SPI0 RX */
#define DMA1_CH2_CCR           (DMA1_BASE + DMA1_CH_OFFSET(2) + 0x00u)
#define DMA1_CH2_CNDTR         (DMA1_BASE + DMA1_CH_OFFSET(2) + 0x04u)
#define DMA1_CH2_CPAR          (DMA1_BASE + DMA1_CH_OFFSET(2) + 0x08u)
#define DMA1_CH2_CMAR          (DMA1_BASE + DMA1_CH_OFFSET(2) + 0x0Cu)

/* ---- CCR bit positions ---- */
#define DMA_CCR_EN             0
#define DMA_CCR_TCIE           1   /* Transfer Complete Interrupt Enable */
#define DMA_CCR_HTIE           2   /* Half Transfer Interrupt Enable */
#define DMA_CCR_TEIE           3   /* Transfer Error Interrupt Enable */
#define DMA_CCR_DIR            4   /* 0: read from peripheral; 1: read from memory */
#define DMA_CCR_CIRC           5   /* Circular mode */
#define DMA_CCR_PINC           6   /* Peripheral increment */
#define DMA_CCR_MINC           7   /* Memory increment */
#define DMA_CCR_PSIZE_SHIFT    8   /* Peripheral size [1:0] */
#define DMA_CCR_MSIZE_SHIFT    10  /* Memory size [1:0] */
#define DMA_CCR_PL_SHIFT       12  /* Priority level [1:0] */

/* ---- ISR/IFCR bit helpers (per channel) ---- */
/* Each channel occupies 4 bits: GIF, TCIF, HTIF, TEIF */
#define DMA_ISR_TCIF(ch)       BIT(1u + ((ch) - 1u) * 4u)
#define DMA_IFCR_CTCIF(ch)     BIT(1u + ((ch) - 1u) * 4u)
#define DMA_IFCR_CGIF(ch)      BIT(0u + ((ch) - 1u) * 4u)
