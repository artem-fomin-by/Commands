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
    long long operator()(const L& left, const R& right) const
    {
        throw std::domain_error("Type " + std::string(typeid(T).name()) + " doesn't support operator ==");
    }
};

template <typename L, typename R>
concept SupportsOperator1 = requires(const L a, const R b)
{
    { a == b } -> std::same_as<bool>;
};

template <typename L, typename R>
using Operator1Wrapper = Operator1WrapperImpl<L, R, SupportsOperator1<T>>;

template <typename T>
template <typename OtherT>
bool Ref<T>::operator==(const Ref<OtherT> & other) const
{
    return Operator1Wrapper<T, OtherT>(*ptr_, *other.ptr_);
}

template <typename T, bool Supports>
struct Operator2WrapperImpl;

template <typename T>
struct Operator2WrapperImpl<T, true>
{
    auto operator()(const T& left, const T& right) const
    {
        return left != right;
    }
};

template <typename T>
struct Operator2WrapperImpl<T, false>
{
    long long operator()(const T& left, const T& right) const
    {
        throw std::domain_error("Type " + std::string(typeid(T).name()) + " doesn't support operator !=");
    }
};

template <typename T>
concept SupportsOperator2 = requires(const T a, const T b)
{
    { a != b } -> std::same_as<bool>;
};

template <typename T>
using Operator2Wrapper = Operator2WrapperImpl<T, SupportsOperator2<T>>;

template <typename T> bool Ref<T>::operator!=(const Ref & other) const
{
    return Operator2Wrapper<T>(*ptr_, *other.ptr_);
}

template <typename T, bool Supports>
struct Operator3WrapperImpl;

template <typename T>
struct Operator3WrapperImpl<T, true>
{
    auto operator()(const T& left, const T& right) const
    {
        return left < right;
    }
};

template <typename T>
struct Operator3WrapperImpl<T, false>
{
    long long operator()(const T& left, const T& right) const
    {
        throw std::domain_error("Type " + std::string(typeid(T).name()) + " doesn't support operator <");
    }
};

template <typename T>
concept SupportsOperator3 = requires(const T a, const T b)
{
    { a == b } -> std::same_as<bool>;
};

template <typename T>
using Operator3Wrapper = Operator3WrapperImpl<T, SupportsOperator3<T>>;

template <typename T> bool Ref<T>::operator<(const Ref & other) const
{
    return Operator3Wrapper<T>(*ptr_, *other.ptr_);
}

template <typename T, bool Supports>
struct Operator4WrapperImpl;

template <typename T>
struct Operator4WrapperImpl<T, true>
{
    auto operator()(const T& left, const T& right) const
    {
        return left > right;
    }
};

template <typename T>
struct Operator4WrapperImpl<T, false>
{
    long long operator()(const T& left, const T& right) const
    {
        throw std::domain_error("Type " + std::string(typeid(T).name()) + " doesn't support operator >");
    }
};

template <typename T>
concept SupportsOperator4 = requires(const T a, const T b)
{
    { a == b } -> std::same_as<bool>;
};

template <typename T>
using Operator4Wrapper = Operator4WrapperImpl<T, SupportsOperator4<T>>;

template <typename T> bool Ref<T>::operator>(const Ref & other) const
{
    return Operator4Wrapper<T>(*ptr_, *other.ptr_);
}

template <typename T, bool Supports>
struct Operator5WrapperImpl;

template <typename T>
struct Operator5WrapperImpl<T, true>
{
    auto operator()(const T& left, const T& right) const
    {
        return left <= right;
    }
};

template <typename T>
struct Operator5WrapperImpl<T, false>
{
    long long operator()(const T& left, const T& right) const
    {
        throw std::domain_error("Type " + std::string(typeid(T).name()) + " doesn't support operator <=");
    }
};

template <typename T>
concept SupportsOperator5 = requires(const T a, const T b)
{
    { a == b } -> std::same_as<bool>;
};

template <typename T>
using Operator5Wrapper = Operator5WrapperImpl<T, SupportsOperator5<T>>;

template <typename T> bool Ref<T>::operator<=(const Ref & other) const
{
    return Operator5Wrapper<T>(*ptr_, *other.ptr_);
}

template <typename T, bool Supports>
struct Operator6WrapperImpl;

template <typename T>
struct Operator6WrapperImpl<T, true>
{
    auto operator()(const T& left, const T& right) const
    {
        return left >= right;
    }
};

template <typename T>
struct Operator6WrapperImpl<T, false>
{
    long long operator()(const T& left, const T& right) const
    {
        throw std::domain_error("Type " + std::string(typeid(T).name()) + " doesn't support operator >=");
    }
};

template <typename T>
concept SupportsOperator6 = requires(const T a, const T b)
{
    { a >= b } -> std::same_as<bool>;
};

template <typename T>
using Operator6Wrapper = Operator6WrapperImpl<T, SupportsOperator6<T>>;

template <typename T> bool Ref<T>::operator>=(const Ref & other) const
{
    return Operator6Wrapper<T>(*ptr_, *other.ptr_);
}

template <typename T, bool Supports>
struct Operator7WrapperImpl;

template <typename T>
struct Operator7WrapperImpl<T, true>
{
    auto operator()(const T& left, const T& right) const
    {
        return left <=> right;
    }
};

template <typename T>
struct Operator7WrapperImpl<T, false>
{
    long long operator()(const T& left, const T& right) const
    {
        throw std::domain_error("Type " + std::string(typeid(T).name()) + " doesn't support operator <=>");
    }
};

template <typename T>
concept SupportsOperator7 = requires(const T a, const T b)
{
    { a <=> b } -> std::integral;
};

template <typename T>
using Operator7Wrapper = Operator7WrapperImpl<T, SupportsOperator7<T>>;

template <typename T> auto Ref<T>::operator<=>(const Ref & other) const
{
    return Operator7Wrapper<T>()(*ptr_, *other.ptr_);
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

#endif // COMMANDS_TYPEUTILITIES_H
