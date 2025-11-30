#ifndef PMERGE_HPP
#define PMERGE_HPP
#include <vector>
#include <deque>
#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <stdlib.h>
#include <stdexcept>
#include <set>
#include <math.h>
#include <ctime>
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
#define LIGHT_GREEN "\033[38;2;144;238;144m"
#define GREY "\033[38;2;128;128;128m"

class PmergeMe
{
    public:
        PmergeMe( void );
        ~PmergeMe( void );
        PmergeMe(const PmergeMe &other);
        PmergeMe &operator=(const PmergeMe &other);
        void addToContainers(unsigned long value);
        bool    contains_dublicates();
        void    sortContainer();
        void    printVector();
        void    printDeque();
        void    sortEachBlockVector(unsigned int i, unsigned int n);
        void    sortEachBlockDeque(unsigned int i, unsigned int n);
        void    mergeInsertionSortVector(unsigned int n);
        void    mergeInsertionSortDeque(unsigned int n);
        void    swapInsideBlockDeque(unsigned int i, unsigned int n, unsigned int j);
        void    swapInsideBlockVector(unsigned int i, unsigned int n, unsigned int j);
        void    jacobsthal(unsigned long size_container);
        void    jacobsthalInsertionVector();
        void    jacobsthalInsertionDeque();
        std::vector<unsigned long>   addVector(unsigned int i, unsigned int j, std::vector<unsigned long> vector);
        std::deque<unsigned long>   addDeque(unsigned int i, unsigned int j, std::deque<unsigned long> deque);
        void    pendToMainVector(unsigned int n, std::vector<unsigned long> main, std::vector<unsigned long> pend);
        void    pendToMainDeque(unsigned int n, std::deque<unsigned long> main, std::deque<unsigned long> pend);
        std::vector<unsigned long> pendEraseVector(unsigned int i, unsigned int n, std::vector<unsigned long> pend);
        std::deque<unsigned long> pendEraseDeque(unsigned int i, unsigned int n, std::deque<unsigned long> pend);
        std::deque<unsigned long> addToMainDeque(unsigned int i, unsigned int n, std::deque<unsigned long> pend, std::deque<unsigned long> main);  
        std::vector<unsigned long> addToMainVector(unsigned int i, unsigned int n, std::vector<unsigned long> pend, std::vector<unsigned long> main);  
        void vectorUpdate(std::vector<unsigned long> main);
        void dequeUpdate(std::deque<unsigned long> main);
        int nbrMaxComparison(unsigned int n);
        bool vectorIsSorted();


        class NotANumberException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : An argument is not a number !");
                }
        };

        class NegativeNumberException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : Only positive number is accepted !");
                }
        };
        class AlreadySortedException: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return ("Error : This sequence is already sorted !");
                }
        };

    private:
        int _nbrComparison;
        unsigned int _k;
        std::deque<unsigned long> _deque;
        std::vector<unsigned long> _vector;
        std::vector<unsigned long> _jacobsthal;
};


#endif