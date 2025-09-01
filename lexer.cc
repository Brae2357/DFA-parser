#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <queue>

enum class TokenType {
	LPAREN, RPAREN,
	LBRACE, RBRACE,
	COMMA, COLON,
	ID, SYMBOL,
	END
};

struct Token {
	TokenType type;
	std::string value;
};

class Lexer {
	std::string input;
	size_t pos;
	std::vector<Token> buffer; // Stores tokens when peaking

public:
	Lexer(const std::string& text) : input(text), pos(0) {}

	// peek n-th token ahead, default to 1 if no parameter given
	Token peek(size_t n = 1) {
		while (buffer.size() < n) {
			buffer.push_back(nextToken());
		}
		return buffer[n - 1];
	}

	Token getToken() {
		if (!buffer.empty()) {
			// consume front token in buffer
			Token token = buffer.front();
			buffer.erase(buffer.begin());
			return token;
		}
		return nextToken();
	}

private:
	void skipWhitespace() {
		while (pos < input.size() && isspace(input[pos])) {
			pos++;
		}
	}

	Token nextToken() {
		skipWhitespace();
		if (pos >= input.size()) {
			return {TokenType::END, ""};
		}

		char c = input[pos];

		// Single character tokens
		if (c == '(') { pos++; return {TokenType::LPAREN, "("}; }
		if (c == ')') { pos++; return {TokenType::RPAREN, ")"}; }
		if (c == '{') { pos++; return {TokenType::LBRACE, "{"}; }
		if (c == '}') { pos++; return {TokenType::RBRACE, "}"}; }
		if (c == ',') { pos++; return {TokenType::COMMA, ","}; }
		if (c == ':') { pos++; return {TokenType::COLON, ":"}; }

		// Identifiers and Symbols: identifiers must have at least 2 characters (letters, digits, underscores)
		if (isalnum(c)) {
			std::string id;
			while (pos < input.size() && (isalnum(input[pos]) || input[pos] == '_')) {
				id += input[pos];
				pos++;
			}
			if (id.size() > 1) {
				return {TokenType::ID, id};
			} else {
				return {TokenType::SYMBOL, id};
			}
		}

		// Unknown character
		std::cerr << "Lexer error: unexpected character '" << c << "' at position " << pos << std::endl;
		pos++;
		return nextToken();
	}
};
