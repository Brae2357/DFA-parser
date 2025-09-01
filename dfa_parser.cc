#include <iostream>
#include "dfa_parser.h"

// DFA
bool DFA::accepts(const std::string& input) const {
	std::string current = startState;
	for (char c : input) {
		std::string symbol{c};

		// Find the iterator for the current state's transitions
		std::unordered_map<std::string, std::unordered_map<std::string, std::string>>::const_iterator it1;
		it1 = transitions.find(current);
		if (it1 == transitions.end()) return false; // state not found
		
		// Get current state's transitions
		const std::unordered_map<std::string, std::string>& transitionMap = it1->second;
		
		// Find the iterator for the next state
		std::unordered_map<std::string, std::string>::const_iterator it2;
		it2 = transitionMap.find(symbol);
		if (it2 == transitionMap.end()) return false; // symbol transition not found
		
		// Move to the next state
		current = it2->second;
	}
	
	// Check if in accept state
	return acceptStates.count(current) > 0;
}

// DFAParser constructor
DFAParser::DFAParser(Lexer& lex) : lexer(lex) {}

// DFAParser
DFA DFAParser::parseDFA() {
	DFA dfa; // Example DFA input: ({q1,q2},{0,1},{q1:{0:q1,1:q2},q2:{0:q1,1:q2}},q1,{q2})
	
	expects(TokenType::LPAREN); // expects '('
	
	dfa.states = parseSets();
	expects(TokenType::COMMA); // expects ','
	
	dfa.alphabet = parseSets();
	expects(TokenType::COMMA); // expects ','
	
	dfa.transitions = parseTransitions();
	expects(TokenType::COMMA); // expects ','
	
	Token start = lexer.getToken();
	if (start.type != TokenType::ID) {
		std::cerr << "Parser error: expected start state ID" << std::endl;
		exit(1);
	}
	dfa.startState = start.value;
	expects(TokenType::COMMA); // expects ','
	
	dfa.acceptStates = parseSets();
	
	expects(TokenType::RPAREN); // expects ')'
	
	return dfa;
}

// Helper method to parse sets of strings
std::unordered_set<std::string> DFAParser::parseSets() {
	std::unordered_set<std::string> result;
	expects(TokenType::LBRACE); // expects '{'
	
	while (true) {
		Token token = lexer.getToken();
		if (token.type == TokenType::RBRACE) break; // end of set (consume RBRACE)
		if (token.type != TokenType::ID && token.type != TokenType::SYMBOL) {
			std::cerr << "Parser error: expected ID or SYMBOL in set, got " << token.value << std::endl;
			exit(1);
		}
		result.insert(token.value);
		
		Token nextToken = lexer.peek();
		if (nextToken.type == TokenType::COMMA) {
			lexer.getToken(); // consume comma
		} else if (nextToken.type == TokenType::RBRACE) {
			continue;
		} else {
			std::cerr << "Parser error: expected ',' or '}' in set" << std::endl;
			exit(1);
		}
	}
	
	return result;
}

// Helper method to parse state transitions
std::unordered_map<std::string, std::unordered_map<std::string, std::string>> DFAParser::parseTransitions() {
	std::unordered_map<std::string, std::unordered_map<std::string, std::string>> result;
	expects(TokenType::LBRACE); // expects '{'
	
	while (true) {
		Token stateToken = lexer.getToken();
		if (stateToken.type == TokenType::RBRACE) break; // end of transitions (consume RBRACE)
		if (stateToken.type != TokenType::ID) {
			std::cerr << "Parser error: expected state ID in transitions, got << " << stateToken.value << std::endl;
			exit(1);
		}
		
		expects(TokenType::COLON); // expects ':'
		expects(TokenType::LBRACE); // expects '{'
		
		std::unordered_map<std::string, std::string> innerMap;
		while (true) {
			Token symbolToken = lexer.getToken();
			if (symbolToken.type == TokenType::RBRACE) break; // end of inner map (consume RBRACE)
			if (symbolToken.type != TokenType::SYMBOL) {
				std::cerr << "Parser error: expected symbol in transition map" << std::endl;
				exit(1);
			}
			
			 expects(TokenType::COLON); // expects ':'
			 Token nextStateToken = lexer.getToken();
			 if (nextStateToken.type != TokenType::ID) {
			 	std::cerr << "Parser error: expected next state ID" << std::endl;
			 	exit(1);
			 }
			 
			 innerMap[symbolToken.value] = nextStateToken.value;
			 
			 Token nextToken = lexer.peek();
			 if (nextToken.type == TokenType::COMMA) {
			 	lexer.getToken(); // consume comma
			 } else if (nextToken.type == TokenType::RBRACE) {
			 	continue;
			 } else {
			 	std::cerr << "Parser error: expected ',' or '}' for inner map" << std::endl;
			 	exit(1);
			 }
		}
		
		result[stateToken.value] = innerMap;
		
		Token nextToken = lexer.peek();
		if (nextToken.type == TokenType::COMMA) {
			lexer.getToken(); // consume comma
		} else if (nextToken.type == TokenType::RBRACE) {
			continue;
		} else {
			std::cerr << "Parser error: expected ',' or '}' for transitions" << std::endl;
			exit(1);
		}
	}
	
	return result;
}

// Helper method to check token types
void DFAParser::expects(TokenType type) {
	Token token = lexer.getToken();
	if (token.type != type) {
		std::cerr << "Parser error: expected token type " << static_cast<int>(type)
				  << " but got type " << static_cast<int>(token.type)
				  << " with value \"" << token.value << "\"" << std::endl;
		exit(1);
	}
}
