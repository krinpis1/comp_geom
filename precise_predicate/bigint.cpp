#include "bigint.h"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>

BigInt::BigInt(const std::string &text)
{
    if (text.empty()) {
        throw std::invalid_argument("empty integer");
    }

    std::size_t pos = 0;
    int parsedSign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        parsedSign = (text[pos] == '-') ? -1 : 1;
        ++pos;
    }

    if (pos == text.size()) {
        throw std::invalid_argument("sign without digits");
    }

    for (std::size_t i = pos; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            throw std::invalid_argument("only decimal integer digits are allowed");
        }
    }

    while (pos < text.size() && text[pos] == '0') {
        ++pos;
    }

    if (pos == text.size()) {
        sign_ = 0;
        return;
    }

    sign_ = parsedSign;
    constexpr std::size_t CHUNK_SIZE = 9;
    std::size_t end = text.size();
    while (end > pos) {
        const std::size_t begin = (end - pos > CHUNK_SIZE)
                                      ? end - CHUNK_SIZE
                                      : pos;
        digits_.push_back(static_cast<std::uint32_t>(
            std::stoul(text.substr(begin, end - begin))));
        end = begin;
    }

    normalize();
}

std::string BigInt::toString() const
{
    if (sign_ == 0) {
        return "0";
    }

    std::ostringstream stream;
    if (sign_ < 0) {
        stream << '-';
    }

    stream << digits_.back();
    for (std::size_t i = digits_.size() - 1; i > 0; --i) {
        stream << std::setw(9) << std::setfill('0') << digits_[i - 1];
    }
    return stream.str();
}

int BigInt::sign() const noexcept
{
    return sign_;
}

BigInt BigInt::multiplyByPowerOfTen(std::size_t power) const
{
    if (sign_ == 0 || power == 0) {
        return *this;
    }

    BigInt result = *this;
    const std::size_t wholeChunks = power / 9;
    const unsigned int remainingDigits = static_cast<unsigned int>(power % 9);

    if (wholeChunks != 0) {
        result.digits_.insert(result.digits_.begin(), wholeChunks, 0);
    }

    if (remainingDigits != 0) {
        static constexpr std::uint32_t powersOfTen[] = {
            1U, 10U, 100U, 1000U, 10000U,
            100000U, 1000000U, 10000000U, 100000000U
        };
        const std::uint64_t factor = powersOfTen[remainingDigits];
        std::uint64_t carry = 0;

        for (std::uint32_t &digit : result.digits_) {
            const std::uint64_t current =
                static_cast<std::uint64_t>(digit) * factor + carry;
            digit = static_cast<std::uint32_t>(current % BASE);
            carry = current / BASE;
        }

        if (carry != 0) {
            result.digits_.push_back(static_cast<std::uint32_t>(carry));
        }
    }

    result.normalize();
    return result;
}

void BigInt::normalize()
{
    while (!digits_.empty() && digits_.back() == 0) {
        digits_.pop_back();
    }

    if (digits_.empty()) {
        sign_ = 0;
    }
}

int BigInt::compareAbs(const BigInt &lhs, const BigInt &rhs)
{
    if (lhs.digits_.size() != rhs.digits_.size()) {
        return lhs.digits_.size() < rhs.digits_.size() ? -1 : 1;
    }

    for (std::size_t i = lhs.digits_.size(); i > 0; --i) {
        if (lhs.digits_[i - 1] != rhs.digits_[i - 1]) {
            return lhs.digits_[i - 1] < rhs.digits_[i - 1] ? -1 : 1;
        }
    }
    return 0;
}

BigInt BigInt::addAbs(const BigInt &lhs, const BigInt &rhs)
{
    BigInt result;
    const std::size_t count = std::max(lhs.digits_.size(), rhs.digits_.size());
    result.digits_.reserve(count + 1);

    std::uint64_t carry = 0;
    for (std::size_t i = 0; i < count; ++i) {
        std::uint64_t current = carry;
        if (i < lhs.digits_.size()) {
            current += lhs.digits_[i];
        }
        if (i < rhs.digits_.size()) {
            current += rhs.digits_[i];
        }

        result.digits_.push_back(static_cast<std::uint32_t>(current % BASE));
        carry = current / BASE;
    }

    if (carry != 0) {
        result.digits_.push_back(static_cast<std::uint32_t>(carry));
    }

    result.sign_ = result.digits_.empty() ? 0 : 1;
    return result;
}

// Requires |lhs| >= |rhs|.
BigInt BigInt::subtractAbs(const BigInt &lhs, const BigInt &rhs)
{
    BigInt result;
    result.digits_.reserve(lhs.digits_.size());

    std::int64_t borrow = 0;
    for (std::size_t i = 0; i < lhs.digits_.size(); ++i) {
        std::int64_t current = static_cast<std::int64_t>(lhs.digits_[i]) - borrow;
        if (i < rhs.digits_.size()) {
            current -= rhs.digits_[i];
        }

        if (current < 0) {
            current += static_cast<std::int64_t>(BASE);
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.digits_.push_back(static_cast<std::uint32_t>(current));
    }

    result.sign_ = 1;
    result.normalize();
    return result;
}

BigInt operator+(const BigInt &lhs, const BigInt &rhs)
{
    if (lhs.sign_ == 0) {
        return rhs;
    }
    if (rhs.sign_ == 0) {
        return lhs;
    }

    if (lhs.sign_ == rhs.sign_) {
        BigInt result = BigInt::addAbs(lhs, rhs);
        result.sign_ = lhs.sign_;
        return result;
    }

    const int comparison = BigInt::compareAbs(lhs, rhs);
    if (comparison == 0) {
        return BigInt();
    }

    if (comparison > 0) {
        BigInt result = BigInt::subtractAbs(lhs, rhs);
        result.sign_ = lhs.sign_;
        return result;
    }

    BigInt result = BigInt::subtractAbs(rhs, lhs);
    result.sign_ = rhs.sign_;
    return result;
}

BigInt operator-(const BigInt &lhs, const BigInt &rhs)
{
    BigInt negated = rhs;
    negated.sign_ = -negated.sign_;
    return lhs + negated;
}

BigInt operator*(const BigInt &lhs, const BigInt &rhs)
{
    if (lhs.sign_ == 0 || rhs.sign_ == 0) {
        return BigInt();
    }

    BigInt result;
    result.digits_.assign(lhs.digits_.size() + rhs.digits_.size() + 1, 0);

    for (std::size_t i = 0; i < lhs.digits_.size(); ++i) {
        std::uint64_t carry = 0;
        std::size_t j = 0;

        while (j < rhs.digits_.size() || carry != 0) {
            const std::uint64_t existing = result.digits_[i + j];
            std::uint64_t current = existing + carry;
            if (j < rhs.digits_.size()) {
                current += static_cast<std::uint64_t>(lhs.digits_[i])
                           * rhs.digits_[j];
            }

            result.digits_[i + j] = static_cast<std::uint32_t>(current % BigInt::BASE);
            carry = current / BigInt::BASE;
            ++j;
        }
    }

    result.sign_ = lhs.sign_ * rhs.sign_;
    result.normalize();
    return result;
}
