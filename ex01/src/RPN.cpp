#include "RPN.hpp"

RPN::RPN()
{
    //std::cout << GREEN << "Serializer constructor called" << RESET << std::endl;
    
}

RPN &RPN::operator=(const RPN &other)
{
	if(this != &other)
	{
        _stack = other._stack;
	}
	return *this;
}

RPN::RPN(const RPN &other)
{
    *this = other;
}

RPN::~RPN( void )
{
    //std::cout << RED << "RPN destructor called" << RESET << std::endl;
}

void RPN::check_arg(std::string arg)
{
    for (size_t i = 1; i < arg.size(); i += 2)
    {
        if (arg[i] != ' ')
            throw SpaceException();
    }
    for (size_t i = 0; i < arg.size(); i += 2)
    {
        if (!(arg[i] == '*' || arg[i] == '+' || arg[i] == '-' || arg[i] == '/' || isdigit(arg[i])))
            throw UnauthorizedCharacterException();
    }

}
void RPN::operator_call(double second_to_last_elt, double last_elt,  char arg)
{
    std::list<int> lst;
    double nbr;
    if (arg == '/')
    {
        if (last_elt == 0)
            throw DivisionByZeroException();
        else
            nbr = second_to_last_elt / last_elt;
    }
    else if (arg == '+')
        nbr = second_to_last_elt + last_elt;
    else if (arg == '-')
        nbr = second_to_last_elt - last_elt;
    else
        nbr = second_to_last_elt * last_elt;
    if (nbr < INT_MIN || nbr > INT_MAX)
        throw NumberTooBigException();
    _stack.push(nbr);
}

void RPN::calcul(std::string arg)
{
    double last_elt;
    double second_to_last_elt;
    for (size_t i = 0; i < arg.size(); i += 2)
    {
        if (isdigit(arg[i]))
        {
            _stack.push(arg[i] - '0');
        }
        else
        {
            if (_stack.size() < 2)
                throw NotEnoughNumberException();
            else
            {
                last_elt = _stack.top();
                _stack.pop();
                second_to_last_elt = _stack.top();
                _stack.pop();
                operator_call(second_to_last_elt, last_elt, arg[i]);
            }
        }     
    }
    if (_stack.size() > 1)
        throw NotEnoughOperatorException();
    std::cout << _stack.top() << std::endl;
}


