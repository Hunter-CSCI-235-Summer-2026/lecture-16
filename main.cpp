#include <cctype> // we use this to check for digits
#include <iostream>
#include <memory>
#include "ArrayStack.h"
#include "StackInterface.h"

int evalPostfix(const std::string& expr)
{
	// 1. Create the stack.
	auto st = std::make_unique<ArrayStack<int>>();
	for (size_t i = 0; i < expr.size(); ++i)
	{
		/* 2. Look at the current character, which could be an integer, an operator ('+', '-', '*', or '/'),
		 *    or even something else. In case it's an operator, we declare ints a and b.
		 */
		char ch = expr[i];
		/* 3. If we're dealing with a digit, convert it to an integer and push it onto the stack.
		 *    In C++, when we treat characters as integers, they are interpreted according to their ASCII values.
		 *    See more here: https://cppreference.com/cpp/language/ascii
		 */
		if (ch >= '0' && ch <= '9')
		{
			int digit = ch - '0';
			st->push(digit);
		}
		/* 4. If we're dealing with an operator, get the top two integers off the stack, operate on them, and
		 *    push the result back onto the stack.
		 */
		else if (ch == '+')
		{
			int a = st->peek();
			st->pop();
			int b = st->peek();
			st->pop();
			st->push(a + b);
		}
		else if (ch == '-')
		{
			int a = st->peek();
			st->pop();
			int b = st->peek();
			st->pop();
			st->push(a - b);
		}
		else if (ch == '*')
		{
			int a = st->peek();
			st->pop();
			int b = st->peek();
			st->pop();
			st->push(a * b);
		}
		else if (ch == '/')
		{
			int a = st->peek();
			st->pop();
			int b = st->peek();
			st->pop();
			st->push(a / b);
		}
	}
	/* 5. Return whatever is on top of the stack. Note that we don't have to worry about a memory leak from not
	 *    deleting the stack because we used a smart pointer!
	 */
	return st->peek();
}

int main()
{
	std::cout << evalPostfix("234+*") << std::endl;
	// should output "14"
	return 0;
}
