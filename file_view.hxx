#pragma once

#if __cplusplus < 202302L
#error out of date c++ version, compile with -stdc++=2c
#elif defined(__clang__) && __clang_major__ < 22
#error out of date clang, compile with latest version
#elif !defined(__clang__) && defined(__GNUC__) && __GNUC__ < 15
#error out of date g++, compile with latest version
#elif defined(_MSC_VER) && _MSC_VER < 19
#error out of date msvc, compile with latest version
#elif !defined(__clang__) && !defined(__GNUC__) && !defined(_MSC_VER)
#error compiler unknown, could not detect gcc, clang, or msvc
#else

#include <concepts>
#include <fstream>
#include <ios>
#include <iterator>
#include <ranges>
#include <type_traits>

namespace irv::views::file {
    namespace detail {        
        template<
            typename                 tp_char_t,
            template<class...> class tp_istream_iterator_tp
        >
        class file_view_base : std::ranges::view_interface<file_view_base<
            tp_char_t,
            tp_istream_iterator_tp
        >> {
        private:
            using m_istream_iterator_t = tp_istream_iterator_tp<tp_char_t>;
            using m_ifstream_t         = std::basic_ifstream<tp_char_t>;
            using m_view_t             = std::ranges::subrange<m_istream_iterator_t>;
            using m_view_iterator_t    = std::ranges::iterator_t<m_view_t>;
            using m_view_sentinel_t    = std::ranges::sentinel_t<m_view_t>;
            
            m_ifstream_t m_ifstream;
            m_view_t     m_base;
        public:            
            file_view_base()
            requires(
                std::default_initializable<m_view_t> &&
                std::default_initializable<m_ifstream_t>
            )
            = default;

            template<typename tp_path_t>
            requires(
                std::constructible_from<
                    m_ifstream_t,
                    tp_path_t,
                    std::ios_base::openmode
                >
            )
            constexpr explicit file_view_base(
                tp_path_t&&             p_path,
                std::ios_base::openmode p_open_mode = std::ios_base::in
            )
            noexcept(
                std::is_nothrow_constructible_v<
                    m_ifstream_t,
                    tp_path_t,
                    std::ios_base::openmode
                > &&
                std::is_nothrow_constructible_v<
                    m_view_t,
                    m_view_iterator_t,
                    m_view_iterator_t
                >
            ) :
            m_ifstream{
                std::forward<tp_path_t>(p_path),
                p_open_mode
            },
            m_base(
                m_view_iterator_t{m_ifstream},
                m_view_iterator_t{}
            )
            {}

            template<typename tp_self_t>
            [[nodiscard]]
            auto constexpr base(this tp_self_t&& p_self)
            noexcept(noexcept(m_view_t{std::forward<tp_self_t>(p_self).m_base}))
            -> decltype(m_view_t{std::forward<tp_self_t>(p_self).m_base}) {
                return m_view_t{std::forward<tp_self_t>(p_self).m_base};
            }

            template<typename tp_self_t>
            [[nodiscard]]
            auto constexpr begin(this tp_self_t&& p_self)
            noexcept(noexcept(std::ranges::begin(std::forward<tp_self_t>(p_self).m_base)))
            -> decltype(std::ranges::begin(std::forward<tp_self_t>(p_self).m_base)) {
                return std::ranges::begin(std::forward<tp_self_t>(p_self).m_base);
            }
            template<typename tp_self_t>
            [[nodiscard]]
            auto constexpr end(this tp_self_t&& p_self)
            noexcept(noexcept(std::ranges::end(std::forward<tp_self_t>(p_self).m_base)))
            -> decltype(std::ranges::end(std::forward<tp_self_t>(p_self).m_base)) {
                return std::ranges::end(std::forward<tp_self_t>(p_self).m_base);
            }
        };
    }

    namespace detail {
        template<
            typename                 tp_char_t,
            template<class...> class tp_istream_iterator_tp
        >
        struct file_base_fn : std::ranges::range_adaptor_closure<file_base_fn<
            tp_char_t,
            tp_istream_iterator_tp
        >> {
            template<typename tp_path_t>
            [[nodiscard]]
            auto constexpr operator()(
                tp_path_t&&             p_path,
                std::ios_base::openmode p_open_mode = std::ios_base::in
            )
            const noexcept(noexcept(
                file_view_base<
                    tp_char_t,
                    tp_istream_iterator_tp
                >{
                    std::forward<tp_path_t>(p_path),
                    p_open_mode
                }
            ))
            -> decltype(
                file_view_base<
                    tp_char_t,
                    tp_istream_iterator_tp
                >{
                    std::forward<tp_path_t>(p_path),
                    p_open_mode
                }
            ) {
                return file_view_base<
                    tp_char_t,
                    tp_istream_iterator_tp
                >{
                    std::forward<tp_path_t>(p_path),
                    p_open_mode
                };
            }
        };
    }
    auto constexpr unformatted =
        detail::file_base_fn<
            char,
            std::istreambuf_iterator
        >{};
    auto constexpr formatted =
        detail::file_base_fn<
            char,
            std::istream_iterator
        >{};
}

#endif
