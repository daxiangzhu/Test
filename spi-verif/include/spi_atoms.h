/*
 * SPI verification atoms.
 *
 * NOT A SDK. NOT A HAL. Each function below is a fixed, hard-coded
 * register sequence with literal parameters. There is no state, no
 * config struct, no enum-driven switch. Every call must compile to
 * the same register sequence it would have produced if inlined by
 * hand into the test case.
 *
 * Rules for adding a new atom:
 *   1. Must be `static inline`.
 *   2. Must take only literal/value arguments (already-computed
 *      register values, byte values, addresses). No `enum mode`.
 *   3. Must contain NO `if/switch` over its arguments. One atom =
 *      one fixed register sequence.
 *   4. Must hold no state, touch no globals.
 *
 * If you find yourself wanting to violate any of these, the logic
 * belongs in the Python generator, not here.
 */
#pragma once

#include <stdint.h>
#include "io.h"
#include "spi_regs.h"

/* Write CR1 verbatim. Caller (or generator) computes the value. */
static inline void spi0_cr1_write(uint32_t cr1_val)
{
    REG_WR(SPI0_CR1, cr1_val);
}

/* Set SPE; assumes CR1 was already configured. */
static inline void spi0_enable(void)
{
    REG_RMW_SET(SPI0_CR1, BIT(SPI_CR1_SPE));
}

/* Wait for BSY=0 then clear SPE. */
static inline void spi0_disable(void)
{
    WAIT_BIT_CLR(SPI0_SR, BIT(SPI_SR_BSY));
    REG_RMW_CLR(SPI0_CR1, BIT(SPI_CR1_SPE));
}

/* Wait for TXE then write one byte. */
static inline void spi0_send_byte(uint8_t b)
{
    WAIT_BIT_SET(SPI0_SR, BIT(SPI_SR_TXE));
    REG_WR(SPI0_DR, b);
}

/* Wait for RXNE then read one byte. */
static inline uint8_t spi0_recv_byte(void)
{
    WAIT_BIT_SET(SPI0_SR, BIT(SPI_SR_RXNE));
    return (uint8_t)REG_RD(SPI0_DR);
}
