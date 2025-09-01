#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include "lexer.cc"

struct DFA {
	std::unordered_set<std::string> states;
	std::unordered_set<std::string> alphabet;
	std::unordered_map<std::string, std::unordered_map<std::string, std::string>> transitions;
	std::string startState;
	std::unordered_set<std::string> acceptStates;
	
	bool accepts(const std::string& input) const;
};

class DFAParser {
public:
	DFAParser(Lexer& lex);
	DFA parseDFA();
	
private:
	Lexer& lexer;
	void expects(TokenType type);
	std::unordered_set<std::string> parseSets();
	std::unordered_map<std::string, std::unordered_map<std::string, std::string>> parseTransitions();
};
