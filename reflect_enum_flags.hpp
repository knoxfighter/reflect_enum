#pragma once

#include <meta>

#include "reflect_enum_general.hpp"

namespace reflect_enum {
    using namespace std::meta;

    inline constexpr struct{} Flags;

    consteval auto has_annotation(info t, info anno) {
        return !annotations_of_with_type(t, anno).empty();
    }
}

template<typename E>
requires std::is_enum_v<E> and (reflect_enum::has_annotation(^^E, ^^decltype(reflect_enum::Flags)))
constexpr E operator|(E lhs, E rhs) {
    return static_cast<E>(std::to_underlying(lhs) | std::to_underlying(rhs));
}
template<typename E>
requires std::is_enum_v<E> and (reflect_enum::has_annotation(^^E, ^^decltype(reflect_enum::Flags)))
constexpr E operator&(E lhs, E rhs) {
    return static_cast<E>(std::to_underlying(lhs) & std::to_underlying(rhs));
}
template<typename E>
requires std::is_enum_v<E> and (reflect_enum::has_annotation(^^E, ^^decltype(reflect_enum::Flags)))
constexpr E& operator|=(E& lhs, E rhs) {
    lhs = lhs | rhs;
    return lhs;
}
template<typename E>
requires std::is_enum_v<E> and (reflect_enum::has_annotation(^^E, ^^decltype(reflect_enum::Flags)))
constexpr E& operator&=(E& lhs, E rhs) {
    lhs = lhs & rhs;
    return lhs;
}
template<typename E>
requires std::is_enum_v<E> and (reflect_enum::has_annotation(^^E, ^^decltype(reflect_enum::Flags)))
constexpr auto operator<=>(E lhs, E rhs) {
    return std::to_underlying(lhs) <=> std::to_underlying(rhs);
}
template<typename E>
requires std::is_enum_v<E> and (reflect_enum::has_annotation(^^E, ^^decltype(reflect_enum::Flags)))
constexpr auto operator==(E lhs, E rhs) {
    return std::to_underlying(lhs) == std::to_underlying(rhs);
}
template<typename E>
requires std::is_enum_v<E> and (reflect_enum::has_annotation(^^E, ^^decltype(reflect_enum::Flags)))
constexpr auto operator<=>(E lhs, std::underlying_type_t<E> rhs) {
    return std::to_underlying(lhs) <=> rhs;
}
template<typename E>
requires std::is_enum_v<E> and (reflect_enum::has_annotation(^^E, ^^decltype(reflect_enum::Flags)))
constexpr auto operator==(E lhs, std::underlying_type_t<E> rhs) {
    return std::to_underlying(lhs) == rhs;
}

namespace reflect_enum {
    using namespace std::meta;

    template<typename E>
    requires std::is_enum_v<std::remove_cvref_t<E>> and (has_annotation(^^std::remove_cvref_t<E>, ^^decltype(Flags)))
    constexpr name_result enum_name(E value, bool with_typenames = false) {
        constexpr auto ET = ^^std::remove_cvref_t<E>;
        constexpr auto arr = reflect_constant_array(enumerators_of(ET));

        std::string res;
        template for (constexpr info I: [: arr :]) {
            if ([:I:] == value) {
                return identifier_of_wrap<I>(with_typenames);
            }
            if (([:I:] & value) != 0) {
                if (!res.empty()) res += '|';
                res += identifier_of_wrap<I>(with_typenames);
            }
        }

        return name_result(std::move(res));
    }

    template<typename E>
    requires std::is_enum_v<E> and (has_annotation(^^E, ^^decltype(Flags)))
    constexpr std::optional<E> enum_cast(std::underlying_type_t<E> value) {
        constexpr auto arr = reflect_constant_array(enumerators_of(^^E));
        auto input = static_cast<E>(value);
        template for (constexpr info I : [: arr :]) {
            if ([: I :] == input) {
                return [: I :];
            }
        }

        E res = static_cast<E>(0);
        template for (constexpr info I : [: arr :]) {
            if (([: I :] & input) != 0) {
                res |= [: I :];
            }
        }

        //  if no valid values are found, or if there are invalid values in the input
        if (res == 0 || res != input) {
            return std::nullopt;
        }

        return res;
    }

    template<typename E>
    requires std::is_enum_v<E> and (has_annotation(^^E, ^^decltype(Flags)))
    constexpr std::optional<E> enum_cast(std::string_view str) {
        if (str.empty()) return std::nullopt;

        constexpr auto arr = reflect_constant_array(enumerators_of(^^E));

        E res = static_cast<E>(0);
        for (auto token : str | std::views::split('|')) {
            auto token_str = std::string_view(token.begin(), token.end());
            bool found = false;
            template for (constexpr info I : [:arr:]) {
                if (token_str == identifier_of(I)) {
                    res |= [: I :];
                    found = true;
                }
            }
            if (!found) {
                return std::nullopt;
            }
        }

        return res;
    }
}
