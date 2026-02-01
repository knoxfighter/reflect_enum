#pragma once

#include <algorithm>
#include <meta>
#include <ranges>

#include "reflect_enum_general.hpp"
#include "reflect_enum_flags.hpp"

namespace reflect_enum {
    using namespace std::meta;

    template<typename E>
    requires std::is_enum_v<std::remove_cvref_t<E>> and (!has_annotation(^^std::remove_cvref_t<E>, ^^decltype(Flags)))
    constexpr auto enum_name(E value, bool with_typename = false) {
        constexpr auto ET = ^^std::remove_cvref_t<E>;
        constexpr auto arr = reflect_constant_array(enumerators_of(ET));

        std::string res;
        template for (constexpr info I: [: arr :]) {
            if (value == [:I:]) {
                return identifier_of_wrap<I>(with_typename);
            }
        }
        return name_result(std::move(res));
    }

    // Obtains enum value from name.
    template<typename E>
    requires std::is_enum_v<E>  and (!has_annotation(^^E, ^^decltype(Flags)))
    constexpr std::optional<E> enum_cast(std::string_view str) {
        constexpr auto arr = reflect_constant_array(enumerators_of(^^E));
        template for (constexpr info I : [: arr :]) {
            if (identifier_of(I) == str) {
                return [: I :];
            }
        }

        return std::nullopt;
    }

    // Obtains enum value from integer value.
    template<typename E>
    requires std::is_enum_v<E> and (!has_annotation(^^E, ^^decltype(Flags)))
    constexpr std::optional<E> enum_cast(std::underlying_type_t<E> value) {
        constexpr auto arr = reflect_constant_array(enumerators_of(^^E));
        auto e = static_cast<E>(value);
        template for (constexpr info I : [: arr :]) {
            if ([: I :] == e) {
                return [: I :];
            }
        }

        return std::nullopt;
    }

    // Returns enum value at specified index.
    template<typename E>
    requires std::is_enum_v<E>
    constexpr std::optional<E> enum_value(std::size_t idx) {
        auto arr = enumerators_of(^^E);
        if (idx < arr.size()) {
            auto i = arr[idx];
            return extract<E>(i);
        }
        return std::nullopt;
    }

    template<typename E>
    requires std::is_enum_v<E>
    constexpr auto enum_values() {
        std::array<E, enumerators_of(^^E).size()> arr;
        std::ranges::copy(enumerators_of(^^E) | std::views::transform([](auto I) { return extract<E>(I); }), arr.begin());
        return arr;
    }

    template<typename E>
    requires std::is_enum_v<E>
    constexpr std::size_t enum_count() {
        return enumerators_of(^^E).size();
    }

    template<typename E>
    requires std::is_enum_v<E>
    constexpr auto enum_names() {
        std::array<std::string_view, enumerators_of(^^E).size()> names;
        std::ranges::copy(enumerators_of(^^E) | std::views::transform([](auto I) { return identifier_of(I); }), names.begin());
        return names;
    }

    template<typename E>
    requires std::is_enum_v<E>
    constexpr auto enum_entries() {
        constexpr auto size = enumerators_of(^^E).size();
        std::array<std::pair<E, std::string_view>, size> entries;
        std::ranges::copy(enumerators_of(^^E) | std::views::transform([](auto I) { return std::pair{extract<E>(I), identifier_of(I)}; }), entries.begin());
        return entries;
    }

    template<typename E>
    requires std::is_enum_v<E>
    constexpr auto enum_contains(E value) {
        return enum_cast<E>(std::to_underlying(value)).has_value();
    }

    template<typename E>
    requires std::is_enum_v<E>
    constexpr auto enum_contains(auto&& value) {
        return enum_cast<E>(std::forward<decltype(value)>(value)).has_value();
    }

    template<typename E>
    requires std::is_enum_v<std::remove_cvref_t<E>>
    constexpr std::optional<std::size_t> enum_index(E value) {
        constexpr auto ET = ^^std::remove_cvref_t<E>;

        constexpr auto arr = reflect_constant_array(enumerators_of(ET));
        std::size_t j = 0;
        template for (constexpr info I : [: arr :]) {
            if ([: I :] == value) {
                return j;
            }
            ++j;
        }

        return std::nullopt;
    }

    template<typename E>
    requires std::is_enum_v<std::remove_cvref_t<E>>
    constexpr auto enum_type_name()
    {
        constexpr auto ET = ^^std::remove_cvref_t<E>;

        return identifier_of(dealias(ET));
    }
}

namespace std {
    template<typename E>
    requires std::is_enum_v<E>
    struct numeric_limits<E> {
        static constexpr E min() {
            auto it = meta::enumerators_of(^^E) | std::views::transform([](auto I) { return meta::extract<E>(I); });
            return std::ranges::min(it);
        }

        static constexpr E max() {
            auto it = meta::enumerators_of(^^E) | std::views::transform([](auto I) { return meta::extract<E>(I); });
            return std::ranges::max(it);
        }
    };
}

template<typename E>
requires std::is_enum_v<E>
struct std::formatter<E, char> {
    bool with_typenames = false;
    constexpr auto parse(std::format_parse_context& ctx) {
        auto pos = ctx.begin();
        while (pos != ctx.end() && *pos != '}') {
            if (*pos == 't') with_typenames = true;
            ++pos;
        }
        return pos;
    }

    auto format(const E value, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "{}", reflect_enum::enum_name(value, with_typenames));
    }
};
