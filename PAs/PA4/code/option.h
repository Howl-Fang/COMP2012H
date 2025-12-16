#ifndef OPTION_H
#define OPTION_H

#include <stdexcept>
#include <iostream>

/**
 * Class which may or may not contain a value.
 * An Option with no value is known as an *empty* option.
 * Options are immutable by design.
 *
 * If a value is present, `has_value` returns `true` and `get` retrieves the value.
 * Otherwise, `has_value` returns `false` and `get` throws an exception.
 *
 * Calling the no-argument constructor creates an empty Option, 
 * and calling the constructor with a value will create an Option with a value.
 *
 * Internally, this is implemented as a pointer to an inner class.
 * This allows us to supply polymorphic behaviour depending on the constructor.
 */
template <typename T>
class Option {
	class OptionImpl {
		public:
			virtual bool has_value() const = 0;
			virtual T get() const = 0;
			virtual ~OptionImpl() = default;
	};
	class None : public OptionImpl {
		public:
			bool has_value() const override { return false; }
			T get() const override { throw std::out_of_range("No value present!"); }
	};
	class Some : public OptionImpl {
		private:
			T other;
		public:
			Some(T other) : other(other) {}
			bool has_value() const override { return true; }
			T get() const override { return other; }
	};
	// Since this is a friend function, the template is out-of-class and requires
	// re-templating with another type (to avoid name conflict)
	template <typename U>
	friend std::ostream& operator<<(std::ostream& os, const Option<U>& opt);
	const OptionImpl* impl;
	public:
		/**
		 * Creates an empty Option.
		 */
		Option() : impl(new None) {};
		/**
		 * Creates an Option holding the given value.
		 *
		 * @param ref The value this Option should hold 
		 */
		Option(const T& ref) : impl(new Some(ref)) {}
		/**
		 * Destructs this Option.
		 */
		~Option() { delete impl; }
		/**
		 * Checks if this Option has a value.
		 *
		 * @return True if the Option is not empty; false otherwise.
		 */
		bool has_value() const { return impl->has_value(); }
		/**
		 * Gets the value in this Option, if it exists.
		 * Otherwise, throw an exception.
		 *
		 * @return The value in this Option; or an exception if it is empty
		 */
		T get() const { return impl->get(); }

		/**
		 * Copy-assigns this Option.
		 *
		 * @param ref The Option to copy
		 * @return A reference to the current Option
		 */
		Option& operator=(const Option<T>& ref) {
			if (this != &ref) {
				delete this->impl;
				// As a side note, this cannot be desugared into a ternary. 
				// This is a C++ limitation.
				if (ref.impl->has_value()) {
					this->impl = new Some(ref.impl->get());
				} else {
					this->impl = new None;
				}
			}
			return *this;
		}
		/**
		 * Copy-constructs a new Option. Internally uses `operator=`.
		 *
		 * @param ref The Option to copy
		 */
		Option(const Option<T>& ref) { *this = ref; }
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const Option<T>& opt) {
	// Unfortunately, I cannot make the Option print the actual value as it might not be printable.
	if (opt.has_value()) {
		os << "Option with some value";
	} else {
		os << "Empty Option";
	}
	return os;
}


#endif
