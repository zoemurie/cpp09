#include "RPN.hpp"

int main(int argc, char **argv)
{
    std::string arg;

    if (argc != 2)
    {
        std::cerr << "One argument needed" << std::endl;
        return (1);
    }
    arg = argv[1];
    RPN rpn;
    try
    {
        rpn.check_arg(arg);
        rpn.calcul(arg);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    
}