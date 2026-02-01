#include <gtest/gtest.h>

#include <print>
#include <meta>

#include "reflect_enum.hpp"
#include "reflect_enum_flags.hpp"
#include "reflect_enum_flags.hpp"

using namespace std::meta;

// namespace anno {
//     struct TestAnno {
//         char value;
//
//         constexpr auto operator()(char c) const {
//             return TestAnno{.value = c};
//         }
//     };
//     inline constexpr auto Test = TestAnno();
// }

enum class [[=reflect_enum::Flags]] Numbers : uint32_t {
    none = 0,
    one = 1 << 0,
    two = 1 << 1,
    three = 1 << 2,
    many = 1 << 30,
};

TEST(ReflectEnumFlagsTests, enum_operators_or) {
    ASSERT_EQ(Numbers::one | Numbers::two, Numbers{3});
    ASSERT_EQ(Numbers::one | Numbers::two | Numbers::three, Numbers{7});
    ASSERT_EQ(Numbers::one | Numbers::two | Numbers::three | Numbers::many, Numbers{0x40000007});

    auto num1 = Numbers::one;
    auto num2 = Numbers::two;
    auto num3 = num1 | num2;
    auto& num1r = num1;
    auto& num2r = num2;
    const auto& num1cr = num1;
    const auto& num2cr = num2;
    ASSERT_EQ(num1 | num2, num3);
    ASSERT_EQ(num1r | num2, num3);
    ASSERT_EQ(num1 | num2r, num3);
    ASSERT_EQ(num1r | num2r, num3);
    ASSERT_EQ(num1cr | num2, num3);
    ASSERT_EQ(num1 | num2cr, num3);
    ASSERT_EQ(num1cr | num2cr, num3);
}

TEST(ReflectEnumFlagsTests, enum_operators_or_assign) {
    auto num1 = Numbers::one;
    auto num2 = Numbers::two;
    num1 |= num2;
    ASSERT_EQ(num1, Numbers{3});
}

TEST(ReflectEnumFlagsTests, enum_operators_and) {
    ASSERT_EQ(Numbers::one & Numbers::two, Numbers::none);
    ASSERT_EQ(Numbers::one & Numbers::three, Numbers::none);
    ASSERT_EQ(Numbers{3} & Numbers::one, Numbers::one);
    ASSERT_EQ(Numbers::one & Numbers{3}, Numbers::one);
}

TEST(ReflectEnumFlagsTests, enum_operators_and_assign) {
    auto num1 = Numbers::one;
    auto num2 = Numbers::two;
    auto num3 = Numbers{3};
    num1 &= num2;
    num2 &= num3;
    ASSERT_EQ(num1, Numbers::none);
    ASSERT_EQ(num2, Numbers::two);
}

TEST(ReflectEnumFlagsTests, enum_name) {
    Numbers cm[3] = {Numbers::one, Numbers::two, Numbers{3}};
    constexpr Numbers cm2[3] = {Numbers::one, Numbers::two, Numbers{3}};
    Numbers cb = Numbers{3};

    static_assert(reflect_enum::enum_name(Numbers::none) == "none");
    static_assert(reflect_enum::enum_name(Numbers::one) == "one");
    static_assert(reflect_enum::enum_name(Numbers::two) == "two");
    static_assert(reflect_enum::enum_name(Numbers{3}) == "one|two");

    ASSERT_EQ(reflect_enum::enum_name(Numbers::none), "none");
    ASSERT_EQ(reflect_enum::enum_name(Numbers::one), "one");
    ASSERT_EQ(reflect_enum::enum_name(Numbers::two), "two");
    ASSERT_EQ(reflect_enum::enum_name(Numbers{3}), "one|two");

    static_assert(reflect_enum::enum_name(cm2[0]) == "one");
    static_assert(reflect_enum::enum_name(cm2[1]) == "two");
    static_assert(reflect_enum::enum_name(cm2[2]) == "one|two");

    ASSERT_EQ(reflect_enum::enum_name(cm[0]), "one");
    ASSERT_EQ(reflect_enum::enum_name(cm[1]), "two");
    ASSERT_EQ(reflect_enum::enum_name(cm[2]), "one|two");

    ASSERT_EQ(reflect_enum::enum_name<Numbers&>(cb), "one|two");
    ASSERT_EQ(reflect_enum::enum_name<const Numbers>(cb), "one|two");
    ASSERT_EQ(reflect_enum::enum_name<const Numbers&>(cb), "one|two");

    constexpr auto name = reflect_enum::enum_name(Numbers{3});
    static_assert(name == "one|two");
    auto name2 = reflect_enum::enum_name(cb);
    ASSERT_EQ(name2, "one|two");
}

TEST(ReflectEnumFlagsTests, enum_name_with_typenames) {
    Numbers cm[3] = {Numbers::one, Numbers::two, Numbers{3}};
    constexpr Numbers cm2[3] = {Numbers::one, Numbers::two, Numbers{3}};
    Numbers cb = Numbers{3};

    static_assert(reflect_enum::enum_name(Numbers::none, true) == "Numbers::none");
    static_assert(reflect_enum::enum_name(Numbers::one, true) == "Numbers::one");
    static_assert(reflect_enum::enum_name(Numbers::two, true) == "Numbers::two");
    static_assert(reflect_enum::enum_name(Numbers{3}, true) == "Numbers::one|Numbers::two");

    ASSERT_EQ(reflect_enum::enum_name(Numbers::none, true), "Numbers::none");
    ASSERT_EQ(reflect_enum::enum_name(Numbers::one, true), "Numbers::one");
    ASSERT_EQ(reflect_enum::enum_name(Numbers::two, true), "Numbers::two");
    ASSERT_EQ(reflect_enum::enum_name(Numbers{3}, true), "Numbers::one|Numbers::two");

    static_assert(reflect_enum::enum_name(cm2[0], true) == "Numbers::one");
    static_assert(reflect_enum::enum_name(cm2[1], true) == "Numbers::two");
    static_assert(reflect_enum::enum_name(cm2[2], true) == "Numbers::one|Numbers::two");

    ASSERT_EQ(reflect_enum::enum_name(cm[0], true), "Numbers::one");
    ASSERT_EQ(reflect_enum::enum_name(cm[1], true), "Numbers::two");
    ASSERT_EQ(reflect_enum::enum_name(cm[2], true), "Numbers::one|Numbers::two");

    ASSERT_EQ(reflect_enum::enum_name<Numbers&>(cb, true), "Numbers::one|Numbers::two");
    ASSERT_EQ(reflect_enum::enum_name<const Numbers>(cb, true), "Numbers::one|Numbers::two");
    ASSERT_EQ(reflect_enum::enum_name<const Numbers&>(cb, true), "Numbers::one|Numbers::two");

    constexpr auto name = reflect_enum::enum_name(Numbers{3}, true);
    static_assert(name == "Numbers::one|Numbers::two");
    auto name2 = reflect_enum::enum_name(cb, true);
    ASSERT_EQ(name2, "Numbers::one|Numbers::two");
}

TEST(ReflectEnumFlagsTests, formatter) {
    ASSERT_EQ(std::format("{}", Numbers::one), "one");
    ASSERT_EQ(std::format("{}", Numbers::two), "two");
    ASSERT_EQ(std::format("{}", Numbers{3}), "one|two");
}

TEST(ReflectEnumFlagsTests, formatter_with_typenames) {
    ASSERT_EQ(std::format("{:t}", Numbers::one), "Numbers::one");
    ASSERT_EQ(std::format("{:t}", Numbers::two), "Numbers::two");
    ASSERT_EQ(std::format("{:t}", Numbers{3}), "Numbers::one|Numbers::two");
}

TEST(ReflectEnumFlagsTests, enum_cast) {
    static_assert(reflect_enum::enum_cast<Numbers>("one") == Numbers::one);
    static_assert(reflect_enum::enum_cast<Numbers>("two") == Numbers::two);
    static_assert(reflect_enum::enum_cast<Numbers>("one|two") == (Numbers::one | Numbers::two));
    static_assert(reflect_enum::enum_cast<Numbers>("one|two|one") == (Numbers::one | Numbers::two));
    static_assert(reflect_enum::enum_cast<Numbers>("one|two|one|ten") == std::nullopt);
    static_assert(reflect_enum::enum_cast<Numbers>("") == std::nullopt);
    static_assert(reflect_enum::enum_cast<Numbers>("none") == Numbers::none);

    ASSERT_EQ(reflect_enum::enum_cast<Numbers>("one"), Numbers::one);
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>("two"), Numbers::two);
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>("one|two"), (Numbers::one | Numbers::two));
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>("one|two|one"), (Numbers::one | Numbers::two));
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>("one|two|one|ten"), std::nullopt);
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>(""), std::nullopt);
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>("none"), Numbers::none);

    static_assert(reflect_enum::enum_cast<Numbers>(2) == Numbers::two);
    static_assert(reflect_enum::enum_cast<Numbers>(1 | 2) == (Numbers::one | Numbers::two));
    static_assert(reflect_enum::enum_cast<Numbers>(1 | 2 | 1) == (Numbers::one | Numbers::two));
    static_assert(reflect_enum::enum_cast<Numbers>(1 | 2 | 1 | 16) == std::nullopt);
    static_assert(reflect_enum::enum_cast<Numbers>(0) == Numbers::none);

    ASSERT_EQ(reflect_enum::enum_cast<Numbers>(2), Numbers::two);
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>(1 | 2), Numbers::one | Numbers::two);
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>(1 | 2 | 1), Numbers::one | Numbers::two);
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>(1 | 2 | 1 | 16), std::nullopt);
    ASSERT_EQ(reflect_enum::enum_cast<Numbers>(0), Numbers::none);
}

TEST(ReflectEnumFlagsTests, enum_contains) {
    static_assert(reflect_enum::enum_contains(Numbers::one));
    static_assert(reflect_enum::enum_contains(Numbers::one | Numbers::two));
    static_assert(reflect_enum::enum_contains(Numbers{3}));
    static_assert(!reflect_enum::enum_contains(Numbers{11}));
    static_assert(reflect_enum::enum_contains<Numbers>(0));
    static_assert(reflect_enum::enum_contains<Numbers>(2));
    static_assert(!reflect_enum::enum_contains<Numbers>(11));
    static_assert(reflect_enum::enum_contains<Numbers>("one"));
    static_assert(reflect_enum::enum_contains<Numbers>("one|two"));
    static_assert(!reflect_enum::enum_contains<Numbers>("Invalid"));

    ASSERT_TRUE(reflect_enum::enum_contains(Numbers::one));
    ASSERT_TRUE(reflect_enum::enum_contains(Numbers::one | Numbers::two));
    ASSERT_TRUE(reflect_enum::enum_contains(Numbers{3}));
    ASSERT_TRUE(!reflect_enum::enum_contains(Numbers{11}));
    ASSERT_TRUE(reflect_enum::enum_contains<Numbers>(0));
    ASSERT_TRUE(reflect_enum::enum_contains<Numbers>(2));
    ASSERT_TRUE(!reflect_enum::enum_contains<Numbers>(11));
    ASSERT_TRUE(reflect_enum::enum_contains<Numbers>("one"));
    ASSERT_TRUE(reflect_enum::enum_contains<Numbers>("one|two"));
    ASSERT_TRUE(!reflect_enum::enum_contains<Numbers>("Invalid"));
}
