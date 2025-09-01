#include <iostream>
#include "dfa_parser.h"

int main() {
	// Example DFA input: ({q1,q2},{0,1},{q1:{0:q1,1:q2},q2:{0:q1,1:q2}},q1,{q2})
	std::cout << "Example DFA input: ({q1,q2},{0,1},{q1:{0:q1,1:q2},q2:{0:q1,1:q2}},q1,{q2})\n" << std::endl;
	
	// Get DFA input
	std::string dfaInput;
	std::cout << "DFA input: ";
	std::getline(std::cin, dfaInput);
	
	// Create lexer
	Lexer lexer(dfaInput);
	
	// Parse DFA
	DFAParser parser(lexer);
	DFA dfa = parser.parseDFA();
	
	// Test strings
	std::cout << "\nEnter strings for the DFA (empty line to quit):\n" << std::endl;
	std::string inputString;
	while (true) {
		std::cout << "> ";
		std::getline(std::cin, inputString);
		
		if (inputString.empty()) break;
		
		if (dfa.accepts(inputString)) {
			std::cout << "Accepted\n" << std::endl;
		} else {
			std::cout << "Rejected\n" << std::endl;
		}
	}
	
	return 0;
}
