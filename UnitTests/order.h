#pragma once
#include <string>
#include <vector>
#include <stdexcept>

struct Money {
    // зберігаємо в копійках, щоб уникнути проблем з плаваючою точкою
    long long cents = 0;

    Money() = default;
    explicit Money(long long cents_) : cents(cents_) {
        if (cents_ < 0) {
            throw std::invalid_argument("Money cannot be negative");
        }
    }

    Money operator+(const Money& other) const {
        return Money{cents + other.cents};
    }

    Money& operator+=(const Money& other) {
        cents += other.cents;
        return *this;
    }

    bool operator==(const Money& other) const {
        return cents == other.cents;
    }
};

struct OrderItem {
    std::string sku;       // код товару
    Money unitPrice;       // ціна за одиницю
    int quantity = 0;      // кількість

    Money total() const {
        return Money{unitPrice.cents * quantity};
    }
};

/// Повертає ціну після застосування знижки в % (0..100)
Money apply_discount(const Money& original, int discountPercent);

/// Повертає ціну з ПДВ у %
/// наприклад, 20% від 10000 коп = 12000 коп
Money apply_vat(const Money& original, int vatPercent);

class Order {
public:
    void add_item(const OrderItem& item);
    std::size_t items_count() const;
    Money subtotal() const;                    // сума без знижок/ПДВ
    Money total_with_discount(int discountPercent) const;
    Money total_with_discount_and_vat(int discountPercent, int vatPercent) const;

    // проста валідація
    bool is_valid() const;

private:
    std::vector<OrderItem> items_;
};
