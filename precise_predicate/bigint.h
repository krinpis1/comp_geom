#ifndef BIGINT_H
#define BIGINT_H

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

// Signed arbitrary-precision integer.
// Digits are stored in base 10^9, least significant digit first.
class BigInt
{
public:
    BigInt() = default;
    explicit BigInt(const std::string &text);

    std::string toString() const;
    int sign() const noexcept;

    // Returns this * 10^power without using a built-in big-number type.
    BigInt multiplyByPowerOfTen(std::size_t power) const;

    friend BigInt operator+(const BigInt &lhs, const BigInt &rhs);
    friend BigInt operator-(const BigInt &lhs, const BigInt &rhs);
    friend BigInt operator*(const BigInt &lhs, const BigInt &rhs);

private:
    static constexpr std::uint64_t BASE = 1000000000ULL;

    int sign_ = 0;
    std::vector<std::uint32_t> digits_;

    void normalize();
    static int compareAbs(const BigInt &lhs, const BigInt &rhs);
    static BigInt addAbs(const BigInt &lhs, const BigInt &rhs);
    static BigInt subtractAbs(const BigInt &lhs, const BigInt &rhs);
};

#endif // BIGINT_H
