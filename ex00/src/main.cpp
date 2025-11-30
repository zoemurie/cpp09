#include "BitcoinExchange.hpp"

int main(int argc, char **argv)
{

    if (argc !=2)
    {
		std::cerr << "Error: could not open file." << std::endl;
		return (1);
	}
    std::ifstream inFile(argv[1]);
    if (!inFile)
	{
		std::cerr << "Error: could not open file." << std::endl;
        return (1);
		
    }
    try
    {
        BitcoinExchange btc(inFile);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    return (0);
}
