#pragma once

#include <iostream>
#include <iomanip>
#include <vector>
#include <stdexcept>
#include <any>
#include <cstdint>
#include <concepts>
#include <type_traits> 
#include <cstring>
#include <cstddef>
#include <typeinfo> 

// ---- [ENUM DEFINITIONS] --------------
// --------------------------------------
enum class TypeFlags : unsigned char
{
	INT_64 = 1,
	STRING = 2,
	BYTE = 3,
	BOOL = 4,
	INT_32 = 5,
	FLOAT = 6,
	DOUBLE = 7,

	COLUMN_DEFINITION = 99,
	RECORD = 100,
};

enum class ValueLengths : unsigned char
{
	BYTE = 1,
	BOOL = 1,
	INT_32 = 4,
	FLOAT = 4,
	STRING = 4,
	INT_64 = 8,
	DOUBLE = 8
};

// --------------------------------------
// --------------------------------------

// ---- [STRUCT DEFINITIONS] -----------
template <typename T>
struct TlvEncoder
{
	T value;
};
	
// --------------------------------------
// --------------------------------------

// ---- [FUNCTION DECLARATIONS] ---------
// --------------------------------------
template <typename T>
void appendLittleEndianEncoding(const T& t_val, std::vector<unsigned char>& buffer)
{
	static_assert(std::is_integral_v<T>, "Error (LE-Encoding): value type must be integral.");

	for (size_t i = 0; i < sizeof(T); i++) {
		buffer.push_back(static_cast<unsigned char>((t_val >> (8 * i)) & 0xFF));
	};
};

// ------ Encoding value based on types ------------

// For integral data types (bool, int32, int64, byte)
template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
void encodingValue(const T& t_val, std::vector<unsigned char>& buffer)
{
	appendLittleEndianEncoding(t_val, buffer);
};

// for floating point data types (float and double)
template <typename T, std::enable_if_t<std::is_floating_point<T>::value, bool> = true>
void encodingValue(const T& t_val, std::vector<unsigned char>& buffer)
{
	int64_t value_as_int = 0;
	// get raw memory bytes representation, store it on value_as_int
	std::memcpy(&value_as_int, &t_val, sizeof(T));
	appendLittleEndianEncoding(value_as_int, buffer);
};

// For string
void encodingValue(std::string& t_val, std::vector<unsigned char>& buffer)
{
	// String can't be empty TODO!!!
	if (t_val.empty()) throw std::invalid_argument("Value can't be empty string");
	
	buffer.insert(buffer.end(),
		std::make_move_iterator(t_val.begin()),
		std::make_move_iterator(t_val.end())
	);
};

template <typename T>
std::vector<unsigned char> tlvBinaryEncoding(T&& t_value, const TypeFlags& type_flag) {
	std::vector<unsigned char> le_buffer;

	// Check for invalid data types
	constexpr bool type_allowed = std::is_same_v<T, int64_t> ||
		std::is_same_v<T, std::string> ||
		std::is_same_v<T, char> ||
		std::is_same_v<T, bool> ||
		std::is_same_v<T, int32_t>;

	static_assert(!type_allowed, "Type unsupported");

	// Encoding type
	le_buffer.push_back(static_cast<unsigned char>(type_flag));

	// Encoding length (fixed-width: 4 bytes)
	int32_t value_len = { 0 };
	if constexpr (std::is_same_v<std::decay_t<T>, std::string>) { // get base type by using std::decay
		value_len = t_value.length();
	}
	else {
		value_len = sizeof(T);
	}
	
	appendLittleEndianEncoding(value_len, le_buffer);
	
	// Encoding value
	encodingValue(t_value, le_buffer);

	return le_buffer;
};
// --------------------------------------
// --------------------------------------



