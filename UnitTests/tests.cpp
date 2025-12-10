#include <gtest/gtest.h>
#include "order.h"

TEST(MoneyTest, ConstructorPositiveValue) {
    Money m(100);
    EXPECT_EQ(m.cents, 100);
}

TEST(MoneyTest, ConstructorNegativeValueThrowsException) {
    EXPECT_THROW(Money(-50), std::invalid_argument);
}

TEST(MoneyTest, OperatorPlus) {
    Money m1(100);
    Money m2(50);
    Money sum = m1 + m2;
    EXPECT_EQ(sum.cents, 150);
}

TEST(MoneyTest, OperatorPlusEquals) {
    Money m1(100);
    Money m2(50);
    m1 += m2;
    EXPECT_EQ(m1.cents, 150);
}

TEST(MoneyTest, OperatorEquality) {
    Money m1(100);
    Money m2(100);
    Money m3(200);

    EXPECT_TRUE(m1 == m2);
    EXPECT_FALSE(m1 == m3);
}

TEST(DiscountTest, ZeroPercent) {
    Money original(1000);
    Money result = apply_discount(original, 0);
    EXPECT_EQ(result.cents, 1000);
}

TEST(DiscountTest, HundredPercent) {
    Money original(1000);
    Money result = apply_discount(original, 100);
    EXPECT_EQ(result.cents, 0);
}

TEST(DiscountTest, InvalidPercentThrows) {
    Money m(100);
    EXPECT_THROW(apply_discount(m, -1), std::invalid_argument);
    EXPECT_THROW(apply_discount(m, 101), std::invalid_argument);
}

TEST(DiscountTest, RoundingLogic) {
    Money original(999);
    Money result = apply_discount(original, 10);
    EXPECT_EQ(result.cents, 900);
}

TEST(VatTest, StandardTwentyPercent) {
    Money original(10000);
    Money result = apply_vat(original, 20);
    EXPECT_EQ(result.cents, 12000);
}

TEST(VatTest, InvalidPercentThrows) {
    Money m(100);
    EXPECT_THROW(apply_vat(m, -5), std::invalid_argument);
    EXPECT_THROW(apply_vat(m, 200), std::invalid_argument);
}

class OrderTest : public ::testing::Test {
protected:
    Order order;
};

TEST_F(OrderTest, AddValidItemIncreasesCount) {
    OrderItem item{"Apple", Money(100), 2};
    order.add_item(item);
    
    EXPECT_EQ(order.items_count(), 1);
}

TEST_F(OrderTest, AddItemWithZeroQuantityThrows) {
    OrderItem item{"Air", Money(100), 0};
    EXPECT_THROW(order.add_item(item), std::invalid_argument);
}

TEST_F(OrderTest, SubtotalCalculation) {
    order.add_item({"Apple", Money(100), 2});
    order.add_item({"Banana", Money(50), 1});

    EXPECT_EQ(order.subtotal().cents, 250);
}

TEST_F(OrderTest, TotalWithDiscount) {
    order.add_item({"Item", Money(1000), 1});
    
    Money result = order.total_with_discount(10);
    EXPECT_EQ(result.cents, 900);
}

TEST_F(OrderTest, TotalWithDiscountAndVatComposition) {
    order.add_item({"Item", Money(1000), 1});

    Money result = order.total_with_discount_and_vat(10, 20);
    EXPECT_EQ(result.cents, 1080);
}

TEST(OrderValidationTest, EmptyOrderIsInvalid) {
    Order order;
    EXPECT_FALSE(order.is_valid());
}

TEST(OrderValidationTest, ItemWithoutSkuIsInvalid) {
    Order order;
    order.add_item({"", Money(100), 1});
    EXPECT_FALSE(order.is_valid());
}

TEST(OrderValidationTest, ItemWithZeroPriceIsInvalid) {
    Order order;
    order.add_item({"Gift", Money(0), 1}); 
    EXPECT_FALSE(order.is_valid());
}

TEST(OrderValidationTest, ValidOrderReturnsTrue) {
    Order order;
    order.add_item({"ValidItem", Money(100), 1});
    EXPECT_TRUE(order.is_valid());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}