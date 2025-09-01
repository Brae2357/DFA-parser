# DFA Parser in C++

## Overview
This project implements a **deterministic finite automaton (DFA) parser** in C++.  
It takes a DFA definition as input, parses it using a custom **lexer** and **parser**, and builds an internal DFA object that can be used to test strings for acceptance.

### Example DFA Inputs
```text
({q1,q2},{0,1},{q1:{0:q1,1:q2},q2:{0:q1,1:q2}},q1,{q2})
```
```text
({q0,q1},{0,1},{q0:{0:q0,1:q1},q1:{0:q1,1:q0}},q0,{q0})
```
```text
({q0,q1,q2,q3},{0,1},{q0:{0:q0,1:q1},q1:{0:q2,1:q1},q2:{0:q0,1:q3},q3:{0:q3,1:q3}},q0,{q3})
```
