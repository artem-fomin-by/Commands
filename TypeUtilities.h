#ifndef COMMANDS_TYPEUTILITIES_H
#define COMMANDS_TYPEUTILITIES_H

#include <memory>

template <typename T>
class Ref : std::enable_shared_from_this<Ref<T>>
{
    std::shared_ptr<T> ptr_;
public:
    Ref() = default;
    Ref(std::shared_ptr<T> ptr) : ptr_(ptr) {}
    Ref(T& value) : ptr_(&value) {};
    Ref(T&& value) : ptr_(std::make_shared<T>(std::move(value))) {};
    Ref(const Ref& ref) = default;
    Ref(Ref&& ref) noexcept = default;
    Ref(std::nullptr_t) : ptr_(nullptr) {}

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

    template<typename OtherT>
    auto operator+(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator-(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator*(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator/(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator%(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator^(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator&(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator|(const Ref<OtherT> & other) const;

    template <typename = void>
    auto operator~() const;

    template <typename = void>
    auto operator!() const;

    template<typename OtherT>
    auto operator<<(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator>>(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator+=(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator-=(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator*=(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator/=(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator%=(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator&=(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator|=(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator>>=(const Ref<OtherT> & other) const;

    template<typename OtherT>
    Ref& operator<<=(const Ref<OtherT> & other) const;

    template <typename = void>
    Ref& operator++() const;

    template <typename = void>
    Ref operator++(int) const;

    template <typename = void>
    Ref& operator--() const;

    template <typename = void>
    Ref operator--(int) const;

    template<typename OtherT>
    auto operator&&(const Ref<OtherT> & other) const;

    template<typename OtherT>
    auto operator||(const Ref<OtherT> & other) const;

    template <typename IndexT>
    auto operator[](IndexT&& index) const;

    template <typename IndexT>
    auto operator[](const Ref<IndexT>& index) const;

    template <typename... Args>
    auto operator()(Args&&... args) const;

    template <typename... Args>
    auto operator()(const Ref<Args>&... args) const;

    operator T&();

    operator const T&();

    template <typename = void>
    auto operator*() const;

    T* operator->();
    const T* operator->() const;

    bool equals(const Ref &other) const;

    T& value();
    const T& value() const;

    template <typename FromT>
    friend Ref staticRefCast(const Ref<FromT> &from) noexcept
    {
        return Ref(std::static_pointer_cast<T>(from.ptr_));
    }

    template <typename FromT>
    friend Ref dynamicRefCast(const Ref<FromT>& from) noexcept
    {
        return Ref(std::dynamic_pointer_cast<T>(from.ptr_));
    }

    template <typename FromT>
    friend Ref constRefCast(const Ref<FromT>& from) noexcept
    {
        return Ref(std::const_pointer_cast<T>(from.ptr_));
    }

    template <typename FromT>
    friend Ref reinterpretRefCast(const Ref<FromT>& from) noexcept
    {
        return Ref(std::reinterpret_pointer_cast<T>(from.ptr_));
    }

    template <typename = void>
    auto begin();

    template <typename = void>
    auto end();

    template <typename = void>
    auto begin() const;

    template <typename = void>
    auto end() const;

    template <typename = void>
    auto cbegin() const;

    template <typename = void>
    auto cend() const;

    template <typename = void>
    auto rbegin();

    template <typename = void>
    auto rend();

    template <typename = void>
    auto rbegin() const;

    template <typename = void>
    auto rend() const;

    template <typename = void>
    auto crbegin() const;

    template <typename = void>
    auto crend() const;
};

template <typename T, typename... Args>
Ref<T> MakeRef(Args&&... args)
{
   return Ref(std::make_shared<T>(std::forward<Args>(args)...));
}

template <typename T>
Ref<T> CopyRef(Ref<T> ref)
{
    return MakeRef<T>(ref.value());
}

template <typename T> bool Ref<T>::operator==(std::nullptr_t) const
{
    return ptr_ == nullptr;
}

template <typename T> bool Ref<T>::operator!=(std::nullptr_t) const
{
    return ptr_ != nullptr;
}

template <typename T>
template <typename OtherT>
bool Ref<T>::operator==(const Ref<OtherT> & other) const
{
    return *ptr_ == *other.ptr_;
}

template <typename T>
template <typename OtherT>
bool Ref<T>::operator!=(const Ref<OtherT> & other) const
{
    return *ptr_ != *other.ptr_;
}

template <typename T>
template <typename OtherT>
bool Ref<T>::operator<(const Ref<OtherT> & other) const
{
    return *ptr_ < *other.ptr_;
}

template <typename T>
template <typename OtherT>
bool Ref<T>::operator>(const Ref<OtherT> & other) const
{
    return *ptr_ > *other.ptr_;
}

template <typename T>
template <typename OtherT>
bool Ref<T>::operator<=(const Ref<OtherT> & other) const
{
    return *ptr_ <= *other.ptr_;
}

template <typename T>
template <typename OtherT>
bool Ref<T>::operator>=(const Ref<OtherT> & other) const
{
    return *ptr_ >= *other.ptr_;
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator<=>(const Ref<OtherT> &other) const
{
    return *ptr_ <=> *other.ptr_;
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator+(const Ref<OtherT> &other) const
{
    auto res = *ptr_ + *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator-(const Ref<OtherT> &other) const
{
    auto res = *ptr_ - *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator*(const Ref<OtherT> &other) const
{
    auto res = *ptr_ * *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator/(const Ref<OtherT> &other) const
{
    auto res = *ptr_ / *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator%(const Ref<OtherT> &other) const
{
    auto res = *ptr_ % *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator^(const Ref<OtherT> &other) const
{
    auto res = *ptr_ ^ *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator&(const Ref<OtherT> &other) const
{
    auto res = *ptr_ & *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator|(const Ref<OtherT> &other) const
{
    auto res = *ptr_ | *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T> template <typename> auto Ref<T>::operator~() const
{
    auto res = ~*ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T> template <typename> auto Ref<T>::operator!() const
{
    auto res = !*ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator<<(const Ref<OtherT> &other) const
{
    auto res = *ptr_ << *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator>>(const Ref<OtherT> &other) const
{
    auto res = *ptr_ >> *other.ptr_;
    return MakeRef<decltype(res)>(std::move(res));
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator+=(const Ref<OtherT> &other) const
{
    *ptr_ += *other.ptr_;
    return *this;
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator-=(const Ref<OtherT> &other) const
{
    *ptr_ -= *other.ptr_;
    return *this;
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator*=(const Ref<OtherT> &other) const
{
    *ptr_ *= *other.ptr_;
    return *this;
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator/=(const Ref<OtherT> &other) const
{
    *ptr_ /= *other.ptr_;
    return *this;
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator%=(const Ref<OtherT> &other) const
{
    *ptr_ %= *other.ptr_;
    return *this;
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator&=(const Ref<OtherT> &other) const
{
    *ptr_ &= *other.ptr_;
    return *this;
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator|=(const Ref<OtherT> &other) const
{
    *ptr_ |= *other.ptr_;
    return *this;
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator>>=(const Ref<OtherT> &other) const
{
    *ptr_ >>= *other.ptr_;
    return *this;
}

template <typename T>
template <typename OtherT>
Ref<T> &Ref<T>::operator<<=(const Ref<OtherT> &other) const
{
    *ptr_ <<= *other.ptr_;
    return *this;
}

template <typename T> template <typename> Ref<T>& Ref<T>::operator++() const
{
    ++*ptr_;
    return *this;
}

template <typename T> template <typename> Ref<T> Ref<T>::operator++(int) const
{
    return MakeRef<T>(*ptr_++);
}

template <typename T> template <typename> Ref<T>& Ref<T>::operator--() const
{
    *ptr_--;
    return *this;
}

template <typename T> template <typename> Ref<T> Ref<T>::operator--(int) const
{
    return MakeRef<T>(*ptr_--);;
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator&&(const Ref<OtherT> &other) const
{
    return *ptr_ && *other.ptr_;
}

template <typename T>
template <typename OtherT>
auto Ref<T>::operator||(const Ref<OtherT> &other) const
{
    return *ptr_ || *other.ptr_;
}

template <typename T> template <typename IndexT> auto Ref<T>::operator[](IndexT&& index) const {
    return (*ptr_)[std::forward<IndexT>(index)];
}

template <typename T>
template <typename IndexT>
auto Ref<T>::operator[](const Ref<IndexT> &index) const
{
    return (*ptr_)[index.value()];
}

template <typename T> template <typename... Args> auto Ref<T>::operator()(Args &&...args) const
{
    return (*ptr_)(std::forward<Args...>(args...));
}

template <typename T>
template <typename... Args>
auto Ref<T>::operator()(const Ref<Args> &...args) const
{
    return (*ptr_)(args.value()...);
}

template <typename T> Ref<T>::operator T &()
{
    return value();
}

template <typename T> Ref<T>::operator const T &() {
    return value();
}

template <typename T> template <typename> auto Ref<T>::operator*() const
{
    return **ptr_;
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

template <typename T> T &Ref<T>::value()
{
    return *ptr_;
}

template <typename T> const T &Ref<T>::value() const
{
    return *ptr_;
}

template <typename T> template <typename> auto Ref<T>::begin()
{
    return ptr_->begin();
}

template <typename T> template <typename> auto Ref<T>::end()
{
    return ptr_->end();
}

template <typename T> template <typename> auto Ref<T>::begin() const
{
    return std::static_pointer_cast<T const>(ptr_)->begin();
}

template <typename T> template <typename> auto Ref<T>::end() const
{
    return std::static_pointer_cast<T const>(ptr_)->end();
}

template <typename T> template <typename> auto Ref<T>::cbegin() const
{
    return ptr_->cbegin();
}

template <typename T> template <typename> auto Ref<T>::cend() const
{
    return ptr_->cend();
}

template <typename T> template <typename> auto Ref<T>::rbegin()
{
    return ptr_->rbegin();
}

template <typename T> template <typename> auto Ref<T>::rend()
{
    return ptr_->rend();
}

template <typename T> template <typename> auto Ref<T>::rbegin() const
{
    return std::static_pointer_cast<T const>(ptr_)->rbegin();
}

template <typename T> template <typename> auto Ref<T>::rend() const
{
    return std::static_pointer_cast<T const>(ptr_)->rend();
}

template <typename T> template <typename> auto Ref<T>::crbegin() const
{
    return ptr_->crbegin();
}

template <typename T> template <typename> auto Ref<T>::crend() const
{
    return ptr_->crend();
}

#endif // COMMANDS_TYPEUTILITIES_H
