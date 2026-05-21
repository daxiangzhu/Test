/*
 * Minimal MMIO / wait macros for verification test cases.
 *
 * Replace these with the platform-specific implementation:
 *   - on RTL simulation: backdoor / front-door access tasks
 *   - on FPGA / silicon bring-up: real volatile pointer access
 *
 * Generated test cases must NOT depend on anything beyond what is
 * declared here.
 */
#pragma once

#include <stdint.h>

#define REG(addr)             (*(volatile uint32_t *)(uintptr_t)(addr))
#define REG_WR(addr, val)     (REG(addr) = (uint32_t)(val))
#define REG_RD(addr)          (REG(addr))
#define REG_RMW_SET(addr, m)  (REG(addr) |= (uint32_t)(m))
#define REG_RMW_CLR(addr, m)  (REG(addr) &= ~(uint32_t)(m))

#define BIT(n)                (1u << (n))

#define WAIT_BIT_SET(addr, mask) do { while ((REG(addr) & (mask)) == 0u) { } } while (0)
#define WAIT_BIT_CLR(addr, mask) do { while ((REG(addr) & (mask)) != 0u) { } } while (0)
