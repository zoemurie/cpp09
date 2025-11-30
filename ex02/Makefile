# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zmurie <marvin@42.fr>                      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/23 14:10:45 by zmurie            #+#    #+#              #
#    Updated: 2025/04/23 14:10:48 by zmurie           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
NAME := PmergeMe
CXX := c++
CXXFLAGS := -Wall -Wextra -Werror -std=c++98 -Iinc -g3

SRC := src/main.cpp src/PmergeMe.cpp

OBJ := $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)


%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re