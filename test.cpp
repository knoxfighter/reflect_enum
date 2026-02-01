#include <gtest/gtest.h>
#include <format>
#include <print>

#include "reflect_enum.hpp"

enum class Color : int {
    Red,
    Green,
    Blue,
    Yellow,
    Purple,
    Pink = Purple,
};

TEST(ReflectEnumTests, enum_name) {
    constexpr Color cr = Color::Red;
    constexpr std::string_view cr_name = reflect_enum::enum_name(cr);
    Color cm[3] = {Color::Red, Color::Green, Color::Blue};
    constexpr Color cm2[3] = {Color::Red, Color::Green, Color::Blue};
    Color cb = Color::Blue;

    static_assert(cr_name == "Red");
    ASSERT_EQ(reflect_enum::enum_name<Color&>(cb), "Blue");
    ASSERT_EQ(reflect_enum::enum_name(cm[1]), "Green");

    static_assert(reflect_enum::enum_name(cm2[1]) == "Green");

    static_assert(reflect_enum::enum_name(Color{0}) == "Red");
    static_assert(reflect_enum::enum_name(Color{3}) == "Yellow");
    static_assert(reflect_enum::enum_name(Color{5})->empty() == true);
    static_assert(reflect_enum::enum_name(Color::Red) == "Red");
    static_assert(reflect_enum::enum_name(Color::Yellow) == "Yellow");
    static_assert(reflect_enum::enum_name(Color::Purple) == "Purple");
    static_assert(reflect_enum::enum_name(Color::Pink) == "Purple");

    constexpr auto name = reflect_enum::enum_name(Color{3});
    static_assert(name == "Yellow");
    ASSERT_EQ(name, "Yellow");
    auto name2 = reflect_enum::enum_name(cb);
    ASSERT_EQ(name2, "Blue");
}

TEST(ReflectEnumTests, enum_name_pre) {
    constexpr Color cr = Color::Red;
    constexpr std::string_view cr_name = reflect_enum::enum_name(cr, true);
    Color cm[3] = {Color::Red, Color::Green, Color::Blue};
    constexpr Color cm2[3] = {Color::Red, Color::Green, Color::Blue};
    Color cb = Color::Blue;

    static_assert(cr_name == "Color::Red");
    ASSERT_EQ(reflect_enum::enum_name<Color&>(cb, true), "Color::Blue");
    ASSERT_EQ(reflect_enum::enum_name(cm[1], true), "Color::Green");

    static_assert(reflect_enum::enum_name(cm2[1], true) == "Color::Green");

    static_assert(reflect_enum::enum_name(Color{0}, true) == "Color::Red");
    static_assert(reflect_enum::enum_name(Color{3}, true) == "Color::Yellow");
    static_assert(reflect_enum::enum_name(Color{5}, true)->empty() == true);
    static_assert(reflect_enum::enum_name(Color::Red, true) == "Color::Red");
    static_assert(reflect_enum::enum_name(Color::Yellow, true) == "Color::Yellow");
    static_assert(reflect_enum::enum_name(Color::Purple, true) == "Color::Purple");
    static_assert(reflect_enum::enum_name(Color::Pink, true) == "Color::Purple");
}

TEST(ReflectEnumTests, enum_cast) {
    static_assert(reflect_enum::enum_cast<Color>("Red") == Color::Red);
    static_assert(reflect_enum::enum_cast<Color>("Green") == Color::Green);
    static_assert(reflect_enum::enum_cast<Color>("Blue") == Color::Blue);
    static_assert(reflect_enum::enum_cast<Color>("Yellow") == Color::Yellow);
    static_assert(reflect_enum::enum_cast<Color>("Purple") == Color::Purple);
    static_assert(reflect_enum::enum_cast<Color>("Pink") == Color::Pink);
    static_assert(reflect_enum::enum_cast<Color>("Invalid") == std::nullopt);

    ASSERT_EQ(reflect_enum::enum_cast<Color>("Red"), Color::Red);
    ASSERT_EQ(reflect_enum::enum_cast<Color>("Green"), Color::Green);
    ASSERT_EQ(reflect_enum::enum_cast<Color>("Blue"), Color::Blue);
    ASSERT_EQ(reflect_enum::enum_cast<Color>("Yellow"), Color::Yellow);
    ASSERT_EQ(reflect_enum::enum_cast<Color>("Purple"), Color::Purple);
    ASSERT_EQ(reflect_enum::enum_cast<Color>("Pink"), Color::Pink);
    ASSERT_EQ(reflect_enum::enum_cast<Color>("Invalid"), std::nullopt);

    static_assert(reflect_enum::enum_cast<Color>(0) == Color::Red);
    static_assert(reflect_enum::enum_cast<Color>(1) == Color::Green);
    static_assert(reflect_enum::enum_cast<Color>(2) == Color::Blue);
    static_assert(reflect_enum::enum_cast<Color>(3) == Color::Yellow);
    static_assert(reflect_enum::enum_cast<Color>(4) == Color::Purple);
    static_assert(reflect_enum::enum_cast<Color>(5) == std::nullopt);

    ASSERT_EQ(reflect_enum::enum_cast<Color>(0), Color::Red);
    ASSERT_EQ(reflect_enum::enum_cast<Color>(1), Color::Green);
    ASSERT_EQ(reflect_enum::enum_cast<Color>(2), Color::Blue);
    ASSERT_EQ(reflect_enum::enum_cast<Color>(3), Color::Yellow);
    ASSERT_EQ(reflect_enum::enum_cast<Color>(4), Color::Purple);
    ASSERT_EQ(reflect_enum::enum_cast<Color>(5), std::nullopt);
}

TEST(ReflectEnumTests, enum_value) {
    static_assert(reflect_enum::enum_cast<Color>(0) == Color::Red);
    static_assert(reflect_enum::enum_value<Color>(1) == Color::Green);
    static_assert(reflect_enum::enum_value<Color>(2) == Color::Blue);
    static_assert(reflect_enum::enum_value<Color>(3) == Color::Yellow);
    static_assert(reflect_enum::enum_value<Color>(4) == Color::Purple);
    static_assert(reflect_enum::enum_value<Color>(5) == Color::Pink);
    static_assert(reflect_enum::enum_value<Color>(6) == std::nullopt);

    ASSERT_EQ(reflect_enum::enum_cast<Color>(0), Color::Red);
    ASSERT_EQ(reflect_enum::enum_value<Color>(1), Color::Green);
    ASSERT_EQ(reflect_enum::enum_value<Color>(2), Color::Blue);
    ASSERT_EQ(reflect_enum::enum_value<Color>(3), Color::Yellow);
    ASSERT_EQ(reflect_enum::enum_value<Color>(4), Color::Purple);
    ASSERT_EQ(reflect_enum::enum_value<Color>(5), Color::Pink);
    ASSERT_EQ(reflect_enum::enum_value<Color>(6), std::nullopt);
}

TEST(ReflectEnumTests, enum_values) {
    constexpr std::array<Color, 6> vals{Color::Red, Color::Green, Color::Blue, Color::Yellow, Color::Purple, Color::Pink};

    static_assert(reflect_enum::enum_values<Color>().size() == 6);
    static_assert(reflect_enum::enum_values<Color>() == vals);
    ASSERT_EQ(reflect_enum::enum_values<Color>(), vals);
}

TEST(ReflectEnumTests, enum_count) {
    static_assert(reflect_enum::enum_count<Color>() == 6);
    ASSERT_EQ(reflect_enum::enum_count<Color>(), 6);
}

TEST(ReflectEnumTests, enum_names) {
    constexpr std::array<std::string_view, 6> vals{"Red", "Green", "Blue", "Yellow", "Purple", "Pink"};

    static_assert(reflect_enum::enum_names<Color>().size() == 6);
    static_assert(reflect_enum::enum_names<Color>() == vals);
    ASSERT_EQ(reflect_enum::enum_names<Color>(), vals);
}

TEST(ReflectEnumTests, enum_entries) {
    constexpr std::array<std::pair<Color, std::string_view>, 6> vals{
        {
            {Color::Red, "Red"},
            {Color::Green, "Green"},
            {Color::Blue, "Blue"},
            {Color::Yellow, "Yellow"},
            {Color::Purple, "Purple"},
            {Color::Pink, "Pink"}
        }};

    static_assert(reflect_enum::enum_entries<Color>().size() == 6);
    static_assert(reflect_enum::enum_entries<Color>() == vals);
    ASSERT_EQ(reflect_enum::enum_entries<Color>(), vals);
}

TEST(ReflectEnumTests, enum_contains) {
    static_assert(reflect_enum::enum_contains(Color::Red));
    static_assert(!reflect_enum::enum_contains(Color{7}));
    static_assert(reflect_enum::enum_contains<Color>(0));
    static_assert(!reflect_enum::enum_contains<Color>(7));
    static_assert(reflect_enum::enum_contains<Color>("Red"));
    static_assert(!reflect_enum::enum_contains<Color>("Invalid"));

    ASSERT_TRUE(reflect_enum::enum_contains(Color::Red));
    ASSERT_TRUE(!reflect_enum::enum_contains(Color{7}));
    ASSERT_TRUE(reflect_enum::enum_contains<Color>(0));
    ASSERT_TRUE(!reflect_enum::enum_contains<Color>(7));
    ASSERT_TRUE(reflect_enum::enum_contains<Color>("Red"));
    ASSERT_TRUE(!reflect_enum::enum_contains<Color>("Invalid"));
}

TEST(ReflectEnumTests, enum_index) {
    constexpr Color cr = Color::Red;
    constexpr auto cr_index = reflect_enum::enum_index(cr);
    Color cm[3] = {Color::Red, Color::Green, Color::Blue};
    constexpr Color cm2[3] = {Color::Red, Color::Green, Color::Blue};
    Color cb = Color::Blue;

    static_assert(cr_index == 0);
    ASSERT_EQ(reflect_enum::enum_index<Color&>(cb), 2);
    ASSERT_EQ(reflect_enum::enum_index(cm[1]), 1);

    static_assert(reflect_enum::enum_index(cm2[1]) == 1);

    static_assert(reflect_enum::enum_index(Color{0}) == 0);
    static_assert(reflect_enum::enum_index(Color{3}) == 3);
    static_assert(reflect_enum::enum_index(Color{5}) == std::nullopt);
    static_assert(reflect_enum::enum_index(Color::Red) == 0);
    static_assert(reflect_enum::enum_index(Color::Yellow) == 3);
    static_assert(reflect_enum::enum_index(Color::Purple) == 4);
    static_assert(reflect_enum::enum_index(Color::Pink) == 4);
}

TEST(ReflectEnumTests, enum_type_name)
{
    static_assert(reflect_enum::enum_type_name<Color>() == "Color");
    static_assert(reflect_enum::enum_type_name<Color&>() == "Color");
    static_assert(reflect_enum::enum_type_name<const Color>() == "Color");
    static_assert(reflect_enum::enum_type_name<const Color&>() == "Color");

    ASSERT_EQ(reflect_enum::enum_type_name<Color>(), "Color");
    ASSERT_EQ(reflect_enum::enum_type_name<Color&>(), "Color");
    ASSERT_EQ(reflect_enum::enum_type_name<const Color>(), "Color");
    ASSERT_EQ(reflect_enum::enum_type_name<const Color&>(), "Color");
}

TEST(ReflectEnumTests, enum_min) {
    enum class Color2 : int {
        Red = 0,
        Green,
        Blue = 5,
        Yellow = -20,
    };
    enum class Color3 : uint {
        Red = 8,
        Green,
        Blue = 5,
        Yellow = 20,
    };

    static_assert(std::numeric_limits<Color>::min() == Color::Red);
    static_assert(std::numeric_limits<Color2>::min() == Color2::Yellow);
    static_assert(std::numeric_limits<Color3>::min() == Color3::Blue);

    ASSERT_EQ(std::numeric_limits<Color>::min(), Color::Red);
    ASSERT_EQ(std::numeric_limits<Color2>::min(), Color2::Yellow);
    ASSERT_EQ(std::numeric_limits<Color3>::min(), Color3::Blue);
}

TEST(ReflectEnumTests, numeric_limits) {
    enum class Color2 : int {
        Red = 0,
        Green = -1,
        Blue = 5,
        Yellow = -20,
    };
    enum class Color3 : uint {
        Red = 8,
        Green,
        Blue = 5,
        Yellow = 3,
    };

    static_assert(std::numeric_limits<Color>::max() == Color::Pink);
    static_assert(std::numeric_limits<Color2>::max() == Color2::Blue);
    static_assert(std::numeric_limits<Color3>::max() == Color3::Green);

    ASSERT_EQ(std::numeric_limits<Color>::max(), Color::Pink);
    ASSERT_EQ(std::numeric_limits<Color2>::max(), Color2::Blue);
    ASSERT_EQ(std::numeric_limits<Color3>::max(), Color3::Green);
}

TEST(ReflectEnumTests, formatter) {
    ASSERT_EQ(std::format("{}", Color::Red), "Red");
    ASSERT_EQ(std::format("{}", Color::Green), "Green");
    ASSERT_EQ(std::format("{}", Color::Blue), "Blue");
    ASSERT_EQ(std::format("{}", Color::Yellow), "Yellow");
    ASSERT_EQ(std::format("{}", Color::Purple), "Purple");
    ASSERT_EQ(std::format("{}", Color::Pink), "Purple");
}

TEST(ReflectEnumTests, formatter_pre) {
     ASSERT_EQ(std::format("{:t}", Color::Red), "Color::Red");
     ASSERT_EQ(std::format("{:t}", Color::Green), "Color::Green");
     ASSERT_EQ(std::format("{:t}", Color::Blue), "Color::Blue");
     ASSERT_EQ(std::format("{:t}", Color::Yellow), "Color::Yellow");
     ASSERT_EQ(std::format("{:t}", Color::Purple), "Color::Purple");
     ASSERT_EQ(std::format("{:t}", Color::Pink), "Color::Purple");
}
