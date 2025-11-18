#!/bin/bash

# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    interactive_test.sh                               :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/31 12:00:00 by luviso-p          #+#    #+#              #
#    Updated: 2025/10/31 12:00:00 by luviso-p         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Colores
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m'

echo -e "${BLUE}╔═══════════════════════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║                 🧪 INTERACTIVE MINISHELL TEST 🧪              ║${NC}"
echo -e "${BLUE}║               Prueba tu minishell paso a paso                 ║${NC}"
echo -e "${BLUE}╚═══════════════════════════════════════════════════════════════╝${NC}"
echo

echo -e "${YELLOW}📋 Lista de comandos para probar:${NC}"
echo
echo -e "${GREEN}1. Básicos:${NC}"
echo "   echo hello world"
echo "   echo \"hello world\""
echo "   echo 'hello world'"
echo
echo -e "${GREEN}2. Variables de entorno:${NC}"
echo "   echo \$USER"
echo "   echo \$HOME"
echo "   echo \$PATH"
echo
echo -e "${GREEN}3. Variables especiales:${NC}"
echo "   echo \$?"
echo "   echo \$\$"
echo
echo -e "${GREEN}4. Expansión en comillas:${NC}"
echo "   echo \"Hello \$USER!\""
echo "   echo 'No expansion: \$USER'"
echo "   echo \$USER lives in \$HOME"
echo
echo -e "${GREEN}5. Variables inexistentes:${NC}"
echo "   echo \$NONEXISTENT"
echo "   echo \"Variable: \$NOEXISTE end\""
echo
echo -e "${GREEN}6. Casos complejos:${NC}"
echo "   echo \"\$USER says hello\" > test.txt"
echo "   echo 'literal \$USER' \"expanded \$USER\""
echo "   echo \$HOME/Documents"
echo
echo -e "${GREEN}7. Comandos de prueba:${NC}"
echo "   ls"
echo "   pwd"
echo "   env | grep USER"
echo
echo -e "${GREEN}8. Para salir:${NC}"
echo "   exit"
echo

echo -e "${YELLOW}🚀 Iniciando minishell...${NC}"
echo -e "${BLUE}Tip: Prueba los comandos de arriba uno por uno${NC}"
echo

# Ejecutar el minishell
./minishell