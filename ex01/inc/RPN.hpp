#ifndef RPN_HPP
#define RPN_HPP
#include <stack>
#include <list>
#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <stdlib.h>
#include <stdexcept>
#include <limits.h>
#define RESET   "\033[0m"
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define ORANGE  "\033[38;2;255;165;0m"
#define PINK    "\033[38;2;255;105;180m"

class RPN
{
    public:
        RPN( void );
        ~RPN( void );
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);
        void check_arg(std::string arg);
        void calcul(std::string arg);
        void operator_call(double second_to_last_elt, double last_elt,  char arg);
    
        class DivisionByZeroException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : Division by zero 😱");
                }
        };
        class UnauthorizedCharacterException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : Unauthorized character ! It has to be digit or operator.");
                }
        };
        class SpaceException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : Each character need to be separated by one space !");
                }
        };
        class NotEnoughOperatorException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : Not enough operators in the RPN. There are still numbers left in the stack !");
                }
        };
        class NotEnoughNumberException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : Not enough numbers in the RPN. There are still opreators left in the stack !");
                }
        };
        class NumberTooBigException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : The number is to big !");
                }
        };
    private :
        std::stack<int, std::list<int> > _stack;
        
};

#endif