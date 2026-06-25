#include <iostream>
#include <memory>
#include "ArrayStack.h"
#include "StackInterface.h"

int evalPostfix(const std::string& expr)
{
	auto st = std::make_unique<ArrayStack<int>>();
	for (size_t i = 0; i < expr.size(); ++i)
	{
		int a = st->pop();
		int b = st->pop();
		if (st->peek() == '+')
			st->push(a + b);
		else if (st->peek() == '-')
			st->push(a - b);
		else if (st->peek() == '*')
			st->push(a * b);
		else if (st->peek() == '/')
			st->push(a / b);
	}
	return 0;
}

int main()
{
	std::cout << evalPostfix("234+*") << std::endl;
	// should output "14"
	return 0;
}
