#include <vector>
#include <format>
#include "operations.hpp"
#include "button_parser.hpp"

#include <fstream>
#include <regex>

// Consume the next character if there is one or throw.
static char safe_read(size_t &pos, const std::string &op_string) {
    if (pos >= op_string.size()) {
        throw std::runtime_error(std::format("Unexpected end of string at {} in {}", pos, op_string));
    }
    pos++;
    return op_string[pos - 1];
}

// Consume the expected next character if there is one or throw if there's not
// or if it is not the expected char.
static void safe_read_expected( char c, size_t & pos, const std::string& op_string ) {
    auto c_read = safe_read(pos, op_string);
    if (c_read != c) {
        throw std::runtime_error(std::format("Expected {} at {} but found {} in {}", c, pos, c_read, op_string));
    }
}

// Consume the next sequence of digits from pos to the next non-digit char and return as a number
static int parse_integer(size_t &pos, const std::string &op_string) {
    auto num = 0;
    while (pos < op_string.size() &&
        op_string[pos] >= '0' &&
        op_string[pos] <= '9') {
        num = (num * 10 ) +op_string[pos] - '0';
        pos++;
    }
    return num;
}

static std::unique_ptr<OperationMulA> parse_mul(size_t &pos, const std::string &op_string) {
    auto num = parse_integer(pos, op_string);
    safe_read_expected(']', pos, op_string);
    return std::make_unique<OperationMulA>(num);
}

static std::unique_ptr<OperationDivA> parse_div(size_t &pos, const std::string &op_string) {
    auto num = parse_integer(pos, op_string);
    safe_read_expected(']', pos, op_string);
    return std::make_unique<OperationDivA>(num);
}

static std::unique_ptr<OperationOct> parse_oct(size_t &pos, const std::string &op_string) {
    safe_read_expected('c', pos, op_string);
    safe_read_expected('t', pos, op_string);
    safe_read_expected(']', pos, op_string);
    return std::make_unique<OperationOct>();
}

static std::unique_ptr<OperationBksp> parse_bksp(size_t &pos, const std::string &op_string) {
    safe_read_expected('k', pos, op_string);
    safe_read_expected('s', pos, op_string);
    safe_read_expected('p', pos, op_string);
    safe_read_expected(']', pos, op_string);
    return std::make_unique<OperationBksp>();
}

static std::unique_ptr<Operation> parse_digit_operation(size_t &pos, const std::string &op_string, int digit) {
    // if the next char is '-' this is a remap, otherwise it's a digit
    auto c = safe_read(pos, op_string);
    if (c == ']') {
        return std::make_unique<OperationA>(digit);
    }

    if ( c != '-' ) {
        throw std::runtime_error(std::format("Expected '-' 'but found {} at {} in {}", c, pos, op_string));
    }
    safe_read_expected('>', pos, op_string);
    c = safe_read(pos, op_string);
    if ( c < '0' || c > '9' ) {
        throw std::runtime_error(std::format("Expected digit but found {} at {} in {}", c, pos, op_string));
    }
    auto digit2 = c - '0';
    safe_read_expected(']', pos, op_string);

    return std::make_unique<OperationRemapAB>(digit, digit2);
}

static std::unique_ptr<Operation> parse_operation(size_t &pos, const std::string &op_string) {
    // Consume any leading space
    char c = ' ';
    while (c == ' ') { c = safe_read(pos, op_string); }
    if ( c != '[') {
        throw std::runtime_error(std::format("Expected '[' but found {} at {} in {}", c, pos, op_string));
    }

    // Next char is * / o b or a digit
    c = safe_read(pos, op_string);
    switch (c) {
        case '*':
            return parse_mul(pos, op_string);
        case '/':
            return parse_div(pos, op_string);
        case 'o': return parse_oct(pos, op_string);
        case 'b': return parse_bksp(pos, op_string);
        default:
            if (c >= '0' && c <= '9') {
                return parse_digit_operation(pos, op_string, c - '0');
            }
            throw std::runtime_error(std::format("Unexpected character {} at {} in {}", c, pos, op_string));
    }
}

//
// Given a string or operations in the form [xxxx]
std::vector<std::unique_ptr<Operation> > parse_operations(const std::string &op_string) {
    std::vector<std::unique_ptr<Operation> > ops;

    size_t pos = 0;
    while (pos < op_string.size()) {
        if (auto op = parse_operation(pos, op_string)) {
            ops.push_back(std::move(op));
        }
    }
    return ops;
}

// Convenience wrapper for above that reads string from a file before parsing it.
std::vector<std::unique_ptr<Operation> > parse_operations_from_file(const std::filesystem::path &path) {
    std::ifstream in{path};
    if ( !in ) {
        throw std::runtime_error(std::format("Couldn't read file at {}", path.string()));
    }
    std::string op_string;
    std::getline(in, op_string);
    return parse_operations(op_string);
}
