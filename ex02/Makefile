# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: waroon <waroon@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/06/27 15:26:18 by waroonwork@       #+#    #+#              #
#    Updated: 2026/12/21 16:22:26 by waroon           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		:=	program

CXX			:=	c++
CXXFLAGS	:=	-Wall -Wextra -Werror -g3 -std=c++98
SUFFIX		:=	.cpp

INC_DIR		:=	includes/
SRCS_DIR	:=	srcs/
OBJS_DIR	:=	objs/

SRCS_FILES	:=	main Base
HEADERS		:=	$(INC_DIR)Base.hpp $(INC_DIR)A.hpp $(INC_DIR)B.hpp $(INC_DIR)C.hpp

SRCS		:=	$(addsuffix $(SUFFIX), $(addprefix $(SRCS_DIR), $(SRCS_FILES)))
OBJS		:=	$(SRCS:$(SRCS_DIR)%$(SUFFIX)=$(OBJS_DIR)%.o)

all			:	$(NAME)

$(NAME)		:	$(OBJS) Makefile
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) $(OBJS) -o $(NAME)

$(OBJS_DIR)%.o	:	$(SRCS_DIR)%$(SUFFIX) $(HEADERS) | $(OBJS_DIR)
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -c $< -o $@

$(OBJS_DIR)	:
	mkdir -p $(OBJS_DIR)

clean		:
	rm -rf $(OBJS_DIR)

fclean		:	clean
	rm -rf $(NAME)

re			:	fclean all

.PHONY		:	all clean fclean re