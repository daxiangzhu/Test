/*
 * SPI0 register map and bit definitions (illustrative, STM32-like).
 *
 * Single source of truth for register addresses and bit offsets.
 * Both the C side and the Python generator reference these names.
 */
#pragma once

#include <stdint.h>

/* ---- Base ---- */
#define SPI0_BASE          0x40013000u

/* ---- Register addresses ---- */
#define SPI0_CR1           (SPI0_BASE + 0x00u)
#define SPI0_CR2           (SPI0_BASE + 0x04u)
#define SPI0_SR            (SPI0_BASE + 0x08u)
#define SPI0_DR            (SPI0_BASE + 0x0Cu)
#define SPI0_CRCPR         (SPI0_BASE + 0x10u)
#define SPI0_RXCRCR        (SPI0_BASE + 0x14u)
#define SPI0_TXCRCR        (SPI0_BASE + 0x18u)

/* ---- CR1 bit positions ---- */
#define SPI_CR1_CPHA       0
#define SPI_CR1_CPOL       1
#define SPI_CR1_MSTR       2
#define SPI_CR1_BR_SHIFT   3   /* BR[2:0] */
#define SPI_CR1_BR_MASK    (0x7u << SPI_CR1_BR_SHIFT)
#define SPI_CR1_SPE        6
#define SPI_CR1_LSBFIRST   7
#define SPI_CR1_SSI        8
#define SPI_CR1_SSM        9
#define SPI_CR1_DFF        11

/* ---- CR2 bit positions ---- */
#define SPI_CR2_RXDMAEN    0   /* RX buffer DMA enable */
#define SPI_CR2_TXDMAEN    1   /* TX buffer DMA enable */

/* ---- SR bit positions ---- */
#define SPI_SR_RXNE        0
#define SPI_SR_TXE         1
#define SPI_SR_BSY         7
