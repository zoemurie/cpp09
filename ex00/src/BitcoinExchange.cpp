#include "BitcoinExchange.hpp"

BitcoinExchange::~BitcoinExchange( void )
{
    //std::cout << RED << "Serializer destructor called" << RESET << std::endl;
}

bool error_bad_input(const std::string input)
{
    std::cerr << "Error: bad input => " << input << std::endl;
    return (false);
}


bool BitcoinExchange::check_date(std::string date)
{
    int	year;
    int month;
	int day;
    if (date[date.size() - 1] != ' ')
        return (error_bad_input(date));
    date = date.substr(0 , date.size() - 1);
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return (error_bad_input(date));
    year = strtod(&date[0], NULL);
    month = strtod(&date[5], NULL);
    day = strtod(&date[8], NULL);
    if (year < 2009 || year > 2025 || month < 1 || month > 12 || day < 1 || day > 31)
        return (error_bad_input(date));
    else if ((year % 4 == 0 && month == 2 && day > 29) || (year % 4 != 0 && month == 2 && day > 28))
        return (error_bad_input(date));
    else if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
        return (error_bad_input(date));
    else if (year == 2009 && month == 1 && day == 1)
        return (error_bad_input(date));
    else
        return (true);

}

bool BitcoinExchange::check_value(const std::string value)
{
    float nbr;
    size_t i  = 0;
    bool is_float = false;
    if (value.size() == 0)
    {
        std::cerr << "Error: bad input empty value" << std::endl;
        return (false);
    }
    if (value[i] == ' ')
        i++;
    if (value[i] == '-')
        i++;
    for (size_t j = i; j < value.size(); j++)
    {
        if ((value[j] == '.' && is_float) || (!isdigit(value[j]) && value[j]!= '.'))
        {
            std::cerr << "Error: bad input => " << value << RESET << std::endl;
            return (false);
        }
        if (value[j] == '.')
            is_float = true;
        nbr = atof(value.c_str());
        if (nbr < 0)
        {
            std::cerr << "Error: not a positive number." << std::endl;
            return (false);
        }
        else if (nbr > 1000)
        {
            std::cerr << "Error: too large a number." << std::endl;
            return (false);
        }
    }
    return (true);
}



int   BitcoinExchange::get_data()
{
    std::ifstream inFile("data.csv", std::ifstream::in);
    if (!inFile)
	{
		std::cerr << "Error: could not open file." << std::endl;
        return (1);
		
    }
    size_t pos;
    std::string date;
    double nbr;
    std::string line;
    getline(inFile, line);
    while (getline(inFile, line))
    {
        pos = line.find(",");
        if (pos == std::string::npos) 
            continue;
        date = line.substr(0 , pos);
        std::string value_str = line.substr(pos + 1);
        
        nbr = atof(value_str.c_str());
        _data[date] = nbr;
}

    return (0);
}

BitcoinExchange::BitcoinExchange(std::ifstream &inFile)
{
    //std::cout << GREEN << "Serializer constructor called" << RESET << std::endl;
    get_data();
    get_input(inFile);
    
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if(this != &other)
	{
        _data = other._data;
	}
	return *this;
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
    *this = other;
}

void BitcoinExchange::print_result(std::string date, std::string str_nbr)
{
    float nbr;
    if(check_date(date) && check_value(str_nbr))
    {
        for (std::map<std::string, float>::iterator it2 = _data.begin(); it2 != _data.end(); ++it2)
        {
            nbr = atof(str_nbr.c_str());
            if (date == it2->first)
            {
                std::cout << date << " => " << nbr << " = " << nbr * it2->second << std::endl;
                break;
            }
            else if (date >  it2->first)
                continue;
            else
            {
                it2--;
                std::cout << date << " => " << nbr << " = " << nbr * it2->second << std::endl;
                break;
            }
        }
    }
}

void BitcoinExchange::get_input(std::ifstream &inFile)
{
    std::string line;
    std::string date;
    size_t pos;
    std::string nbr;
    getline(inFile, line);
    if (line != "date | value")
        throw std::invalid_argument("Error: first line doesn't have : date | value");
    while (getline(inFile, line))
    {
        pos = line.find("|");
        date = line.substr(0 , pos);
        nbr = line.substr(pos + 1);
        print_result(date, nbr);
    }
}

 