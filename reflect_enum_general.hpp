#pragma once

#include <meta>

namespace reflect_enum {
    using namespace std::meta;

    struct name_result {
        std::unique_ptr<std::string> str;
        std::string_view view;

        constexpr name_result(std::string&& str) {
            if consteval {
                view = std::define_static_string(str);
            } else {
                this->str = std::make_unique<std::string>(std::move(str));
                view = *this->str;
            }
        }

        constexpr operator std::string_view() const { return view; }
        constexpr auto operator<=>(const name_result& other) const {
            return view <=> other.view;
        }
        template<typename T>
        constexpr auto operator<=>(const T& other) const {
            return view <=> other;
        }
        template<typename T>
        constexpr auto operator==(const T& other) const {
            return view == other;
        }
        constexpr auto operator->() const {
            return &view;
        }
    };

    template<info I>
    constexpr auto identifier_of_wrap(bool pre) {
        std::string res;
        if (pre) {
            res += identifier_of(type_of(I));
            res += "::";
        }
        res += identifier_of(I);
        return name_result(std::move(res));
    }
}

template<>
struct std::formatter<reflect_enum::name_result, char> {
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(const reflect_enum::name_result& value, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "{}", value.view);
    }
};
