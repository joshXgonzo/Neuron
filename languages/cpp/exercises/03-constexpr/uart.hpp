#ifndef UART_HPP
#define UART_HPP

#include <cstdint>

namespace uart {

constexpr std::uint32_t kBase = 0xFED00000;
constexpr std::uint32_t kRegData = 0x00;
constexpr std::uint32_t kRegStatus = 0x05;
constexpr std::uint32_t kStatusTxRdy = 1u << 5;
constexpr std::uint32_t kStatusRxRdy = 1u << 0;
constexpr std::uint32_t kFifoSize = 16;
constexpr std::uint32_t kTimeoutUs = 1000 * 1000;

// Rounds to the nearest divisor instead of truncating.
constexpr std::uint32_t baud_divisor(std::uint32_t clk, std::uint32_t baud) {
  return (clk + 8 * baud) / (16 * baud);
}

}  // namespace uart

#endif  // UART_HPP
