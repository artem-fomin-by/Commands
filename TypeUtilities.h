#ifndef COMMANDS_TYPEUTILITIES_H
#define COMMANDS_TYPEUTILITIES_H

#include <memory>
#include <stdexcept>

template <typename T>
class Ref
{
    std::shared_ptr<T> ptr_;

public:
    Ref() = default;
    explicit Ref(std::shared_ptr<T> ptr) : ptr_(ptr) {}
    Ref(const Ref& ref) = default;
    Ref(Ref&& ref) noexcept = default;

    Ref& operator=(const Ref& ref) = default;
    Ref& operator=(Ref&& ref) noexcept = default;

    bool operator==(std::nullptr_t) const;
    bool operator!=(std::nullptr_t) const;

    template<typename OtherT>
    bool operator==(const Ref<OtherT> &other) const;

    template<typename OtherT>
    bool operator!=(const Ref<OtherT> &other) const;

    template<typename OtherT>
    bool operator<(const Ref<OtherT> &other) const;

    template<typename OtherT>
    bool operator>(const Ref<OtherT> &other) const;

    template<typename OtherT>
    bool operator<=(const Ref<OtherT> &other) const;

    template<typename OtherT>
    bool operator>=(const Ref<OtherT> &other) const;

    template<typename OtherT>
    auto operator<=>(const Ref<OtherT> &other) const;

    T* operator->();
    const T* operator->() const;

    bool equals(const Ref &other) const;

    T& operator*();
    const T& operator*() const;
};

template <typename T, typename... Args>
Ref<T> MakeRef(Args&&... args)
{
   return Ref(std::make_shared<T>(std::forward<Args>(args)...));
}

template <typename T> bool Ref<T>::operator==(std::nullptr_t) const
{
    return ptr_ == nullptr;
}

template <typename T> bool Ref<T>::operator!=(std::nullptr_t) const
{
    return ptr_ != nullptr;
}

template <typename L, typename R, bool Supports>
struct Operator1WrapperImpl;

template <typename L, typename R>
struct Operator1WrapperImpl<L, R, true>
{
    auto operator()(const L& left, const R& right) const
    {
        return left == right;
    }
};

template <typename L, typename R>
struct Operator1WrapperImpl<L, R, false>
{
    long long operator()(const L&, const R&) const
    {
        throw std::domain_error("Operator " + std::string(typeid(L).name()) + " == " + std::string(typeid(R).name()) + " is not supported");
    }
};

template <typename L, typename R>
concept SupportsOperator1 = requires(const L a, const R b)
{
    { a == b } -> std::same_as<bool>;
};

template <typename L, typename R>
using Operator1Wrapper = Operator1WrapperImpl<L, R, SupportsOperator1<L, R>>;

template <typename T>
template <typename OtherT>
bool Ref<T>::operator==(const Ref<OtherT> & other) const
{
    return Operator1Wrapper<T, OtherT>(*ptr_, *other.ptr_);
}

template <typename L, typename R, bool Supports>
struct Operator2WrapperImpl;

template <typename L, typename R>
struct Operator2WrapperImpl<L, R, true>
{
    auto operator()(const L& left, const R& right) const
    {
        return left != right;
    }
};

template <typename L, typename R>
struct Operator2WrapperImpl<L, R, false>
{
    long long operator()(const L&, const R&) const
    {
        throw std::domain_error("Operator " + std::string(typeid(L).name()) + " != " + std::string(typeid(R).name()) + " is not supported");
    }
};

template <typename L, typename R>
concept SupportsOperator2 = requires(const L a, const R b)
{
    { a != b } -> std::same_as<bool>;
};

template <typename L, typename R>
using Operator2Wrapper = Operator2WrapperImpl<L, R, SupportsOperator2<L, R>>;

template <typename T>
template <typename OtherT>
bool Ref<T>::operator!=(const Ref<OtherT> & other) const
{
    return Operator2Wrapper<T, OtherT>(*ptr_, *other.ptr_);
}

template <typename L, typename R, bool Supports>
struct Operator3WrapperImpl;

template <typename L, typename R>
struct Operator3WrapperImpl<L, R, true>
{
    auto operator()(const L& left, const R& right) const
    {
        return left < right;
    }
};

template <typename L, typename R>
struct Operator3WrapperImpl<L, R, false>
{
    long long operator()(const L&, const R&) const
    {
        throw std::domain_error("Operator " + std::string(typeid(L).name()) + " < " + std::string(typeid(R).name()) + " is not supported");
    }
};

template <typename L, typename R>
concept SupportsOperator3 = requires(const L a, const R b)
{
    { a < b } -> std::same_as<bool>;
};

template <typename L, typename R>
using Operator3Wrapper = Operator3WrapperImpl<L, R, SupportsOperator3<L, R>>;

template <typename T>
template <typename OtherT>
bool Ref<T>::operator<(const Ref<OtherT> & other) const
{
    return Operator3Wrapper<T, OtherT>(*ptr_, *other.ptr_);
}

template <typename L, typename R, bool Supports>
struct Operator4WrapperImpl;

template <typename L, typename R>
struct Operator4WrapperImpl<L, R, true>
{
    auto operator()(const L& left, const R& right) const
    {
        return left > right;
    }
};

template <typename L, typename R>
struct Operator4WrapperImpl<L, R, false>
{
    long long operator()(const L&, const R&) const
    {
        throw std::domain_error("Operator " + std::string(typeid(L).name()) + " > " + std::string(typeid(R).name()) + " is not supported");
    }
};

template <typename L, typename R>
concept SupportsOperator4 = requires(const L a, const R b)
{
    { a > b } -> std::same_as<bool>;
};

template <typename L, typename R>
using Operator4Wrapper = Operator4WrapperImpl<L, R, SupportsOperator4<L, R>>;

template <typename T>
template <typename OtherT>
bool Ref<T>::operator>(const Ref<OtherT> & other) const
{
    return Operator4Wrapper<T, OtherT>(*ptr_, *other.ptr_);
}

template <typename L, typename R, bool Supports>
struct Operator5WrapperImpl;

template <typename L, typename R>
struct Operator5WrapperImpl<L, R, true>
{
    auto operator()(const L& left, const R& right) const
    {
        return left <= right;
    }
};

template <typename L, typename R>
struct Operator5WrapperImpl<L, R, false>
{
    long long operator()(const L&, const R&) const
    {
        throw std::domain_error("Operator " + std::string(typeid(L).name()) + " <= " + std::string(typeid(R).name()) + " is not supported");
    }
};

template <typename L, typename R>
concept SupportsOperator5 = requires(const L a, const R b)
{
    { a <= b } -> std::same_as<bool>;
};

template <typename L, typename R>
using Operator5Wrapper = Operator5WrapperImpl<L, R, SupportsOperator5<L, R>>;

template <typename T>
template <typename OtherT>
bool Ref<T>::operator<=(const Ref<OtherT> & other) const
{
    return Operator5Wrapper<T, OtherT>(*ptr_, *other.ptr_);
}

template <typename L, typename R, bool Supports>
struct Operator6WrapperImpl;

template <typename L, typename R>
struct Operator6WrapperImpl<L, R, true>
{
    auto operator()(const L& left, const R& right) const
    {
        return left >= right;
    }
};

template <typename L, typename R>
struct Operator6WrapperImpl<L, R, false>
{
    long long operator()(const L&, const R&) const
    {
        throw std::domain_error("Operator " + std::string(typeid(L).name()) + " >= " + std::string(typeid(R).name()) + " is not supported");
    }
};

template <typename L, typename R>
concept SupportsOperator6 = requires(const L a, const R b)
{
    { a >= b } -> std::same_as<bool>;
};

template <typename L, typename R>
using Operator6Wrapper = Operator6WrapperImpl<L, R, SupportsOperator6<L, R>>;

template <typename T>
template <typename OtherT>
bool Ref<T>::operator>=(const Ref<OtherT> & other) const
{
    return Operator6Wrapper<T, OtherT>(*ptr_, *other.ptr_);
}

template <typename L, typename R, bool Supports>
struct Operator7WrapperImpl;

template <typename L, typename R>
struct Operator7WrapperImpl<L, R, true>
{
    auto operator()(const L& left, const R& right) const
    {
        return left <=> right;
    }
};

template <typename L, typename R>
struct Operator7WrapperImpl<L, R, false>
{
    long long operator()(const L&, const R&) const
    {
        throw std::domain_error("Operator " + std::string(typeid(L).name()) + " <=> " + std::string(typeid(R).name()) + " is not supported");
    }
};

template <typename L, typename R>
concept SupportsOperator7 = requires(const L a, const R b)
{
    { a <=> b } -> std::integral;
};

template <typename L, typename R>
using Operator7Wrapper = Operator7WrapperImpl<L, R, SupportsOperator7<L, R>>;

template <typename T>
template <typename OtherT>
auto Ref<T>::operator<=>(const Ref<OtherT> & other) const
{
    return Operator7Wrapper<T, OtherT>()(*ptr_, *other.ptr_);
}

template <typename T> T *Ref<T>::operator->()
{
    return ptr_.get();
}

template <typename T> const T *Ref<T>::operator->() const
{
    return ptr_.get();
}

template <typename T>
bool Ref<T>::equals(const Ref & other) const
{
    return ptr_ == other.ptr_;
}

template <typename T> T &Ref<T>::operator*()
{
    return *ptr_;
}

template <typename T> const T &Ref<T>::operator*() const
{
    return *ptr_;
}

#endif // COMMANDS_TYPEUTILITIES_H
