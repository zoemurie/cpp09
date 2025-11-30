#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cerr << "ERROR : At least one number needed" << std::endl;
        return (0);
    }
    try
    {
        unsigned long value;
        PmergeMe oui;
        for (int i = 1; i < argc; i++)
        {
            if (argv[i][0] == '-')
            {
                std::cerr << "Error : Only positive number is accepted !" << std::endl;
                return (1);
            }
            for (int j = 0; argv[i][j]; j++)
            {
                if (!isdigit(argv[i][j]))
                {
                    std::cerr << "Error : An argument is not a number !" << std::endl;
                    return (1);
                }
            }
            value = strtoul( argv[i], NULL, 10); 
            oui.addToContainers(value);
        }
        if (oui.contains_dublicates())
        {
            std::cerr << "Error : Duplicate values!" << std::endl;
            return (1);
        }
        oui.sortContainer();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }  
    return (0);
}
