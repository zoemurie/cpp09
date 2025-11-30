#ifndef BITCOIN_EXCHANGE_HPP
#define BITCOIN_EXCHANGE_HPP
#include <map>
#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <stdlib.h>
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

class BitcoinExchange
{
    public:
        BitcoinExchange(std::ifstream &inFile);
        BitcoinExchange( void );
        ~BitcoinExchange( void );
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        void get_input(std::ifstream &inFile);
        int get_data();
        void print_result(std::string date, std::string nbr);
        bool check_date(std::string date);
        bool check_value(const std::string value);


    private :
        std::map<std::string, float> _data;
        
};

#endif