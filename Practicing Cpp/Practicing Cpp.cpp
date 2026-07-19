import std;
import <string>;


void show_compiler() {
	#if defined _MSC_VER
		std::print("{0}\n", "Visual C++");
	#elif defined __clang__
		std::print("{0}\n", "Clang\n");
	#elif definedd __GNUG__
		std::print("{0}\n", "GCC\n");
	#else
		std::print("{0}\n", "Unknown compiler");
	#endif
}


void show_architecture() {
#if defined _MSC_VER

#if defined _M_X64
	std::print("{0}\n", "AMD64");
#elif defined _M_IX86
	std::print("{0}\n", "INTEL x86");
#elif defined _M_ARM
	std::print("{0}\n", "ARM");
#else
	std::print("{0}\n", "Unknown");
#endif

#elif defined __clang__ || __GNUG__

#if defined __amd64__
	std::print("{0}\n", "AMD64");
#elif defined __i386__
	std::print("{0}\n", "INTEL x86");
#elif defined __arm__
	std::print("{0}\n", "ARM");
#else 
	std::print("{0}\n", "Unknown");
#endif

#else 
#error Unknown compiler
#endif
}


namespace binary 
{
	using byte8 = unsigned char;
	using byte16 = unsigned short;
	using byte32 = unsigned int;


	namespace binary_literals 
	{
		namespace binary_literals_internals
		{
			template <typename CharT, char... bits>
			struct binary_struct;

			template <typename CharT, char... bits>
			struct binary_struct<CharT, '0', bits...>
			{
				static constexpr CharT value{
					binary_struct < CharT, bits...>::value };
			};

			template <typename CharT, char... bits>
			struct binary_struct<CharT, '1', bits...> {

				static constexpr CharT value{
					static_cast<CharT>(1 << sizeof...(bits)) |
					binary_struct<CharT, bits...>::value };
			};

			template<typename CharT>
			struct binary_struct<CharT>
			{
				static constexpr CharT value{ 0 };
			};
		}

		template<char... bits>
		constexpr byte8 operator""_b8() 
		{
			static_assert(
				sizeof...(bits) <= 8,
				"binary literal b8 must be up to 8 digits long"
				);

			return binary_literals_internals::binary_struct<byte8, bits...>::value;
		}


		template<char... bits>
		constexpr byte16 operator""_b16()
		{
			static_assert(
				sizeof...(bits) <= 16,
				"binary literal b16 must be up to 16 digits long"
				);

			return binary_literals_internals::binary_struct<byte16, bits...>::value;
		}


		template<char... bits>
		constexpr byte32 operator""_b32()
		{
			static_assert(
				sizeof...(bits) <= 32,
				"binary literal b32 must be up to 32 digits long"
				);

			return binary_literals_internals::binary_struct<byte32, bits...>::value;
		}

	}
}

template<typename CharT>
using tstring = std::basic_string<CharT, std::char_traits<CharT>,
										std::allocator<CharT>>;

template<typename CharT>
bool is_valid_format(tstring<CharT> const& pattern,
	tstring<CharT> const& text) {

	auto rx = std::basic_regex<CharT>{
		pattern, std::regex_constants::icase };

	return std::regex_match(text, rx);
}



constexpr int fib(int const n) {
	return n <= 2 ? 1 : fib(n - 1) + fib(n - 2);
}


//void sample()
//{
//	std::function<int(int const)> lfib =
//		[&lfib](int const n)
//		{
//			return <= 2 ? 1 : lfib(n - 1) + lfig(n - 2);
//		};
//	auto f10 = lfib(10);
//}


//std::function<int(int const)> fib_create() {
//	std::function<int(int const)> f = [](int const n) {
//		std::function<int(int const)> lfib = [&lfib](int n) {
//
//		}
//	}
//}


template<typename T>
auto func1(T const i) {
	return 2 * i;
}



template<typename T>
T add(T value) {
	return value;
}

template<typename T, typename... Ts>
T add(T head, Ts... rest)
{
	return head + add(rest...);
}

template <typename T>
struct wrapper
{
	T const& value;
};

template <typename T>
constexpr auto operator<(wrapper<T> const& lhs,
						 wrapper<T> const& rhs)
{
	return wrapper<T> {
		lhs.value < rhs.value ? lhs.value : rhs.value};
}


template <typename... Ts>
constexpr auto min(Ts&&... args)
{
	return (wrapper<Ts>{args} < ...).value;
}



enum class unit { kilogram, liter, meter, piece, };

template <unit U>
class quantity
{
	const double amount;
public:
	constexpr explicit quantity(double const a) : amount(a){}
	explicit operator double() const { return amount; }
};


template <unit U>
constexpr quantity<U> operator+(
	quantity<U> const& q1, 
	quantity<U> const& q2)
{
	return quantity<U>(static_cast<double>(q1) + static_cast<double>(q2));
}

template <unit U>
constexpr quantity<U> operator-(
	quantity<U> const& q1, 
	quantity<U> const& q2)
{
	return quantity<U>(static_cast<double>(q1) - static_cast<double>(q2));
}


namespace unit_literals
{
	constexpr quantity<unit::kilogram> operator "" _kg (long double const amount) 
	{
		return quantity<unit::kilogram>
		{static_cast<double>(amount)};
	}

	constexpr quantity<unit::kilogram> operator "" _kg(unsigned long long const amount)
	{
		return quantity<unit::kilogram>
		{static_cast<double>(amount)};
	}
		
	constexpr quantity<unit::liter> operator "" _l(long double const amount)
	{
		return quantity<unit::liter>
		{static_cast<double>(amount)};
	}

	constexpr quantity<unit::meter> operator "" _m(long double const amount)
	{
		return quantity<unit::meter>
		{static_cast<double>(amount)};
	}

	constexpr quantity<unit::piece> operator "" _pcs(unsigned long long const amount)
	{
		return quantity<unit::piece>
		{static_cast<double>(amount)};
	}


}



namespace string_library {
	template <typename CharT>
	using tstring = std::basic_string<CharT, std::char_traits<CharT>,
		std::allocator<CharT>>;

	template<typename CharT>
	using tstringstream = std::basic_stringstream<CharT, std::char_traits<CharT>,
		std::allocator<CharT>>;


	template<typename CharT>
	inline tstring<CharT> to_upper(tstring<CharT> text) {
		std::transform(std::begin(text), std::end(text),
			std::begin(text), toupper);
		return text;
	}

	template<typename CharT>
	inline tstring<CharT> to_lower(tstring<CharT> text) {
		std::transform(std::begin(text), std::end(text),
			std::begin(text), tolower);
		return text;
	}

	template<typename CharT>
	inline tstring<CharT> reverse(tstring<CharT> text) {
		std::reverse(std::begin(text), std::end(text));
		return text;
	}

	template<typename CharT>
	inline tstring<CharT> trim(tstring<CharT> const& text) {
		auto first{ text.find_first_not_of(' ') };
		auto last{ text.find_last_not_of(' ') };
		return text.substr(first, (last - first + 1));
	}

	template<typename CharT>
	inline tstring<CharT> trimleft(tstring<CharT> const& text) {
		auto first{ text.find_first_not_of(' ') };
		return text.substr(first, text.size() - first);
	}

	template<typename CharT>
	inline tstring<CharT> trimright(tstring<CharT> const& text) {
		auto last{ text.find_last_not_of(' ') };
		return text.substr(0, last + 1);
	}

	template<typename CharT>
	inline tstring<CharT> trim(tstring<CharT> const& text, tstring<CharT> const& chars) {
		auto first{ text.find_first_not_of(chars) };
		auto last{ text.find_last_not_of(chars) };
		return text.substr(first, (last - first + 1));
	}

	template<typename CharT>
	inline tstring<CharT> trimleft(tstring<CharT> const& text, tstring<CharT> const& chars) {
		auto first{ text.find_first_not_of(chars) };
		return text.substr(first, text.size() - first);
	}

	template<typename CharT>
	inline tstring<CharT> trimright(tstring<CharT> const& text, tstring<CharT> const& chars) {
		auto last{ text.find_last_not_of(chars) };
		return text.substr(0, last + 1);
	}


	template<typename CharT>
	inline tstring<CharT> remove(tstring<CharT> text, CharT const ch) {
		auto start = std::remove_if(
			std::begin(text), std::end(text),
			[=](CharT const c) { return c == ch; });
		text.erase(start, std::end(text));
		return text;
	}

	template<typename CharT>
	inline std::vector<tstring<CharT>> split(tstring<CharT> text, CharT const delimiter)
	{
		auto sstr = tstringstream<CharT>{ text };
		auto tokens = std::vector<tstring<CharT>>{};
		auto token = tstring<CharT>{};
		while (std::getline(sstr, token, delimiter))
			if (!token.empty(), tokens.push_back(token));
		return tokens;
	}
}



consteval unsigned int factorial(unsigned int const n) {
	return n > 1 ? n * factorial(n - 1) : 1;
}





//auto ltest = [](std::string const& email) {
//	std::cout << std::setw(30) << std::left
//		<< email << " : "
//		<< (is_valid_format(email) ?
//			"valid format" : "invalid format")
//		<< '\n';
//	};




auto main(void) -> int {

	using namespace std::string_literals;

	show_compiler();
	show_architecture();

	auto t7{ UR"(TEXT)"s};
	//std::print("{0}\n", t7);

	auto s1 = add(1, 2, 3, 4, 5);
	std::print("{0}\n", s1);

	auto s2 = add("Hello"s, " "s, "Luke"s);
	std::print("{0}\n", s2);

	auto m = min(3, 4, 2, 5, 1);
	std::print("{0}\n", m);

	{
		//using namespace units;
		using namespace unit_literals;

		auto q1{ 1_kg };
		auto q2{ 4.5_kg };
		auto q3{ q1 + q2 };
		auto q4{ q1 - q2 };
		//auto q5{ 1.0_m + 1_pcs };
		//auto q6{ 1_l };
		//auto q7{ 2.0_pcs };
	}


	{
		using namespace std::chrono_literals;
		using namespace std::complex_literals;

		auto timer{ 2h + 42min + 15s };
		auto year{ 2020y };
		auto day{ 15d };
		auto c{ 12.0 + 4.5i };
	}

	{
		using namespace binary;
		using namespace binary_literals;
		using namespace binary_literals_internals;

		auto b1{ 1010_b8 };
		auto b2{ 101010101010_b16 };
		auto b3{ 10101010101010101010101010_b32 };
		//auto b4{ 0011111111_b8 };
		//auto b5{ 00111111111111111_b16 };
		//auto b6{ 001111111111111111111111111111111_b32 };
	}

	{
		auto filename{ R"(C:\User\Luke\Documents)"s };
		auto pattern{ R"((\w+)=(\d+)$)"s};
		auto sqlselect{
			R"(SELECT *
			FROM Books
			WHERE Publisher='Packtpub'
			ORDER BY PubDate DESC)"s
		};

	}


	{

		using namespace string_library;

		auto ut{ to_upper("this is not UPPERCASE"s) };
		print("{0}\n", ut);

		auto lt{ to_lower("THIS IS NOT lowercase"s) };
		print("{0}\n", lt);

		auto rt{ reverse("Telewizor"s) };
		print("{0}\n", rt);


	}

	{

		
		std::vector<std::any> a{};
		
		auto f = factorial(25);
		std::print("{0}\n", f);


	}


	return 0;
}