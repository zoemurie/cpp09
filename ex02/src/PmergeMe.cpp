#include "PmergeMe.hpp"

PmergeMe::PmergeMe(): _nbrComparison(0), _k(0)
{
    //std::cout << GREEN << "PmergeMe constructor called" << RESET << std::endl;
    
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if(this != &other)
	{
        _vector = other._vector;
        _nbrComparison = other._nbrComparison;
        _k = other._k;
        _deque = other._deque;
        _jacobsthal = other._jacobsthal;
	}
	return *this;
}

PmergeMe::PmergeMe(const PmergeMe &other)
{
    *this = other;
}

PmergeMe::~PmergeMe( void )
{
    //std::cout << RED << "PmergeMe destructor called" << RESET << std::endl;
}

void PmergeMe::addToContainers(unsigned long value)
{
    _vector.push_back(value);
    _deque.push_back(value);
}

bool   PmergeMe::contains_dublicates()
{
    std::set<unsigned long> tree;
     for(size_t i = 0; i < _vector.size(); i++)
    {
        std::pair<std::set<unsigned long>::iterator, bool> result = tree.insert(_vector[i]);
        if (!result.second)
            return true;
    }
    return false;
}

void PmergeMe::swapInsideBlockVector(unsigned int i, unsigned int n, unsigned int j)
{
    if (j >= n / 2)
        return;
    std::swap(_vector[i -n/ 2 - 1 - j],  _vector[i- 1 - j]);
    swapInsideBlockVector(i, n, j + 1);
}

void PmergeMe::sortEachBlockVector(unsigned int i, unsigned int n)
{
    if (i > _vector.size())
        return;
    _nbrComparison++;
    // std::cout << PINK << "nbr compar swap : " << _nbrComparison << RESET << std::endl;
    if (_vector[i - n / 2 - 1] > _vector[i - 1] )
    {
            swapInsideBlockVector(i,n,0);
    }
    sortEachBlockVector(i + n, n);
}

void PmergeMe::mergeInsertionSortVector(unsigned int n)
{
    // printVector();
    if (n > _vector.size())
        return;
    sortEachBlockVector(n, n);
    // printVector();
    mergeInsertionSortVector(n * 2);
}

std::vector<unsigned long>   PmergeMe::addVector(unsigned int i, unsigned int j, std::vector<unsigned long> vector)
{
    if ( j > _vector.size())
    {
        return (vector);
    }
    for (;i < j; i++)
    {
        vector.push_back(_vector[i]);
    }
    return (vector);
}

std::vector<unsigned long> PmergeMe::pendEraseVector(unsigned int i, unsigned int n, std::vector<unsigned long> pend)
{
    if ( i >= pend.size())
        i = pend.size() - 1;
    for (unsigned int j = 0; j < n; j++)
    {
        pend.erase(pend.begin() + i - j);
    }
    // std::cout << ORANGE << "PEND : ";
    // for(size_t i = 0; i < pend.size(); i++)
    //     std::cout << pend[i] << " ";
    // std::cout << RESET << std::endl;
    return (pend);
}

std::vector<unsigned long> PmergeMe::addToMainVector(unsigned int i, unsigned int n, std::vector<unsigned long> pend, std::vector<unsigned long> main)
{
    unsigned long start = 0;
    //unsigned long end = pow (2, _k + 1) - 1;
    // if (end > main.size() / n)
    //     end = main.size() / n;
    unsigned long end = main.size() / n;
    unsigned long mid;
    if (i >= pend.size())
        i = pend.size() - 1;
    // std::cout << "pend[i] : " << pend[i] << std::endl;
    while (start <= end)
    {
        // std::cout << PINK << "nbr compar dicho : " << _nbrComparison << RESET << std::endl;
        if (end == 1 && pend[i] < main[n - 1])
        {
            _nbrComparison++;
            end = 0;
            break;
        }
        if (end == 0 || end == 1)
            break;
        _nbrComparison++;
        mid = (end + start) / 2;
        if (main[mid * n - 1] > pend[i])
            end = mid - 1;
        else
            start = mid + 1;
    }
    end = end * n;
    for (unsigned int j = 0; j < n; j++)
    {
        if (i -(n - 1) + j >= pend.size())
            i = pend.size() - 1;
        main.insert(main.begin() + end + j, pend[i - (n - 1) + j]);
    }
    // std::cout << CYAN << "MAIN : ";
    // for(size_t i = 0; i<main.size(); i++)
    //         std::cout << main[i] << " ";
    //     std::cout << RESET << std::endl;
    return (main);
}

void    PmergeMe::vectorUpdate(std::vector<unsigned long> main)
{
    for (unsigned int i = 0; i < main.size(); i++)
    {
        _vector[i] = main[i];
    }
}

void    PmergeMe::pendToMainVector(unsigned int n, std::vector<unsigned long> main, std::vector<unsigned long> pend)
{
    unsigned int i = 2;
    unsigned int index1;
    unsigned int index2;
    unsigned int minus_index = 0;
    while(pend.size()!= 0)
    {
        index1 = _jacobsthal[i];
        index2 = _jacobsthal[i + 1];
        //_k = i - 1;
        for (unsigned int j = 0; j < index2 - index1; j++)
        {
            if (pend.size()== 0)
                break;
            main = addToMainVector((index2 - 1 - j - minus_index) * n - 1, n, pend, main);
            pend = pendEraseVector((index2 - 1 - j - minus_index) * n - 1, n, pend);
        }
        minus_index = index2 - index1;
        i++;
    }
    vectorUpdate(main);
}

void    PmergeMe::jacobsthalInsertionVector()
{
    std::vector<unsigned long> main;
    std::vector<unsigned long> pend;
    unsigned int n = 2;
    while(n * 2 <= _vector.size())
        n = n * 2;
    n = n / 2;
    for (; n > 0; n = n / 2)
    {
        pend.clear();
        main.clear();
        main = addVector(0, n, main);
        // std::cout <<std::endl;
        // std::cout << GREEN << "n : " << n << RESET << std::endl;
        for (unsigned int i = n; i <= _vector.size(); i+= 2 * n)
        {
            main = addVector(i, i + n, main);
            pend = addVector( i + n, i + 2 * n, pend);
        }
        // std::cout << LIGHT_GREEN << "CONTAINER : ";
        // printVector();
        // std::cout << "PEND : ";
        // for(size_t i = 0; i < pend.size(); i++)
        //     std::cout << pend[i] << " ";
        // std::cout << std::endl;
        // std::cout << "MAIN : ";
        // for(size_t i = 0; i<main.size(); i++)
        //     std::cout << main[i] << " ";
        // std::cout << RESET <<  std::endl;
        if (pend.size())
        {
            pendToMainVector(n, main, pend);
        }
            
    }
}

void PmergeMe::sortContainer()
{
    if (vectorIsSorted())
        throw AlreadySortedException();
    _nbrComparison = 0;
    std::cout << "Before : ";
    printVector();
    jacobsthal(_vector.size());
    clock_t start = clock();
    // std::cout << MAGENTA << "STEP 1" << RESET << std::endl;
    mergeInsertionSortVector(2);
    // printVector();
    // std::cout << std::endl << MAGENTA << "STEP 2" << RESET << std::endl;
    jacobsthalInsertionVector();
    clock_t end = clock();
    std::cout << "After : ";
    printVector();
    double elapsed_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    std::cout << "Time to process a range of " << _vector.size() << " elements with std::vector : " << elapsed_ms << " ms" << std::endl;
    start = clock();
    mergeInsertionSortDeque(2);
    jacobsthalInsertionDeque();
    end = clock();
    elapsed_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    std::cout << "Time to process a range of " << _deque.size() << " elements with std::deque : " << elapsed_ms << " ms" << std::endl;
    // if (vectorIsSorted())
    // {
    //     std::cout << PINK << "BRAVO" << RESET << std::endl;
    // }
    // else
    //     std::cout << PINK << "NONNNNNNNNNNNNNNN" << RESET << std::endl;
    // printDeque();
    //nbrMaxComparison(_vector.size());
    //std::cout << "nbr of comparison : " << _nbrComparison << std::endl;
}

void    PmergeMe::printVector()
{
    for(size_t i = 0; i<_vector.size(); i++)
        std::cout << _vector[i] << " ";
    std::cout << std::endl;
}

void    PmergeMe::jacobsthal(unsigned long size_container)
{
    _jacobsthal.push_back(0);
    //std::cout << "Number of elements : " << size_container << std::endl;
    for (unsigned long j = 1; _jacobsthal[j - 1] < size_container ; j++)
    {
        _jacobsthal.push_back((pow(2, j) - pow(- 1, j)) / 3);
    }
    // std::cout << PINK << "JACOBSTHAL : ";
    // for(size_t i = 0; i<_jacobsthal.size(); i++)
    //     std::cout << _jacobsthal[i] << " ";
    // std::cout << RESET << std::endl;
}

void    PmergeMe::swapInsideBlockDeque(unsigned int i, unsigned int n, unsigned int j)
{
    if (j >= n / 2)
        return;
    std::swap(_deque[i -n/ 2 - 1 - j],  _deque[i- 1 - j]);
    swapInsideBlockDeque(i, n, j + 1);
}

void PmergeMe::sortEachBlockDeque(unsigned int i, unsigned int n)
{
    if (i > _vector.size())
        return;
    if (_deque[i - n / 2 - 1] > _deque[i - 1] )
    {
            swapInsideBlockDeque(i,n,0);
    }
    sortEachBlockDeque(i + n, n);
}

void PmergeMe::mergeInsertionSortDeque(unsigned int n)
{
    if (n > _deque.size())
        return;
    sortEachBlockDeque(n, n);
    // printDeque();
    mergeInsertionSortDeque(n * 2);
}

std::deque<unsigned long>   PmergeMe::addDeque(unsigned int i, unsigned int j, std::deque<unsigned long> deque)
{
    if ( j > _deque.size())
    {
        return (deque);
    }
    for (;i < j; i++)
    {
        deque.push_back(_deque[i]);
    }
    return (deque);
}

std::deque<unsigned long> PmergeMe::addToMainDeque(unsigned int i, unsigned int n, std::deque<unsigned long> pend, std::deque<unsigned long> main)
{
    unsigned long start = 0;
    //unsigned long end = pow (2, _k + 1) - 1;
    // if (end > main.size() / n)
    //     end = main.size() / n;
    unsigned long end = main.size() / n;
    unsigned long mid;
    if (i >= pend.size())
        i = pend.size() - 1;
    // std::cout << "pend[i] : " << pend[i] << std::endl;
    while (start <= end)
    {
        // std::cout << PINK << "nbr compar dicho : " << _nbrComparison << RESET << std::endl;
        if (end == 1 && pend[i] < main[n - 1])
        {
            _nbrComparison++;
            end = 0;
            break;
        }
        if (end == 0 || end == 1)
            break;
        _nbrComparison++;
        mid = (end + start) / 2;
        if (main[mid * n - 1] > pend[i])
            end = mid - 1;
        else
            start = mid + 1;
    }
    end = end * n;
    for (unsigned int j = 0; j < n; j++)
    {
        if (i -(n - 1) + j >= pend.size())
            i = pend.size() - 1;
        main.insert(main.begin() + end + j, pend[i - (n - 1) + j]);
    }
    // std::cout << CYAN << "MAIN : ";
    // for(size_t i = 0; i<main.size(); i++)
    //         std::cout << main[i] << " ";
    //     std::cout << RESET << std::endl;
    return (main);
}

void    PmergeMe::dequeUpdate(std::deque<unsigned long> main)
{
    for (unsigned int i = 0; i < main.size(); i++)
    {
        _deque[i] = main[i];
    }
}

std::deque<unsigned long> PmergeMe::pendEraseDeque(unsigned int i, unsigned int n, std::deque<unsigned long> pend)
{
    if ( i >= pend.size())
        i = pend.size() - 1;
    for (unsigned int j = 0; j < n; j++)
    {
        pend.erase(pend.begin() + i - j);
    }
    // std::cout << ORANGE << "PEND : ";
    // for(size_t i = 0; i < pend.size(); i++)
    //     std::cout << pend[i] << " ";
    // std::cout << RESET << std::endl;
    return (pend);
}

void    PmergeMe::pendToMainDeque(unsigned int n, std::deque<unsigned long> main, std::deque<unsigned long> pend)
{
    unsigned int i = 2;
    unsigned int index1;
    unsigned int index2;
    unsigned int minus_index = 0;
    while(pend.size()!= 0)
    {
        index1 = _jacobsthal[i];
        index2 = _jacobsthal[i + 1];
        //_k = i - 1;
        for (unsigned int j = 0; j < index2 - index1; j++)
        {
            if (pend.size()== 0)
                break;
            main = addToMainDeque((index2 - 1 - j - minus_index) * n - 1, n, pend, main);
            pend = pendEraseDeque((index2 - 1 - j - minus_index) * n - 1, n, pend);
        }
        minus_index = index2 - index1;
        i++;
    }
    dequeUpdate(main);
}

void    PmergeMe::jacobsthalInsertionDeque()
{
    std::deque<unsigned long> main;
    std::deque<unsigned long> pend;
    unsigned int n = 2;
    while(n * 2 <= _deque.size())
        n = n * 2;
    n = n / 2;
    for (; n > 0; n = n / 2)
    {
        pend.clear();
        main.clear();
        main = addDeque(0, n, main);
        // std::cout <<std::endl;
        // std::cout << GREEN << "n : " << n << RESET << std::endl;
        for (unsigned int i = n; i <= _vector.size(); i+= 2 * n)
        {
            main = addDeque(i, i + n, main);
            pend = addDeque( i + n, i + 2 * n, pend);
        }
        // std::cout << LIGHT_GREEN << "CONTAINER : ";
        // printVector();
        // std::cout << "PEND : ";
        // for(size_t i = 0; i < pend.size(); i++)
        //     std::cout << pend[i] << " ";
        // std::cout << std::endl;
        // std::cout << "MAIN : ";
        // for(size_t i = 0; i<main.size(); i++)
        //     std::cout << main[i] << " ";
        // std::cout << RESET <<  std::endl;
        if (pend.size())
        {
            pendToMainDeque(n, main, pend);
        }
            
    }
}


void    PmergeMe::printDeque()
{
    for(size_t i = 0; i<_deque.size(); i++)
        std::cout << _deque[i] << " ";
    std::cout << std::endl;
}

int PmergeMe::nbrMaxComparison(unsigned int n)
{
    int sum = 0;
    for (unsigned int k = 1; k <= n; ++k)
    {
        double value = (3.0 / 4.0) * k;
        sum += static_cast<int>(ceil(log2(value)));
    }
    std::cout << "Number max comparison : " << sum << std::endl;
    return sum;
}

bool PmergeMe::vectorIsSorted()
{
    for (unsigned int i = 1; i < _vector.size(); i++)
    {
        if (_vector[i - 1] > _vector[i])
            return (false);
    }
    return (true);
}