# Sistema de Automação Desktop C++

## Overview

Este é um aplicativo de automação desktop inteiramente desenvolvido em C++ com interface de console/terminal. O aplicativo oferece funcionalidades de clique automático, simulação de teclado, anti-AFK e automação de tarefas. Utiliza uma interface de menu em terminal com design ASCII elegante e operação totalmente em C++.

## User Preferences

Preferred communication style: Simple, everyday language.

## System Architecture

### Application Architecture
- **Technology**: Pure C++ application with console interface
- **Interface**: Terminal-based menu system with ASCII art design
- **Threading**: Multi-threaded automation engine with pthread support
- **Platform Support**: Cross-platform with simulation mode for Replit environment
- **Core Components**: 
  - `automation.cpp/h`: Engine de automação multi-threading
  - `main.cpp`: Interface de console e lógica de menu principal

### Features
- **Auto Clicker**: Cliques automáticos configuráveis (posição, botão, intervalo, quantidade)
- **Key Smasher**: Simulação de sequência de teclas com opção de randomização
- **Anti-AFK**: Sistema anti-idle com múltiplas estratégias (movimento do mouse, teclas, cliques, scroll)
- **Auto Tasker**: Automação de sequência de tarefas complexas
- **Status Monitor**: Monitoramento em tempo real de todos os módulos
- **Emergency Stop**: Parada de emergência para todos os processos

### Simulation Mode
- **Replit Compatible**: Modo de simulação especial para ambiente Replit
- **Safe Operation**: Todas as operações são logadas sem modificar o sistema
- **Full Functionality**: Todos os recursos disponíveis para teste e demonstração

## External Dependencies

### Build Dependencies
- **G++ Compiler**: Suporte a C++17 com bibliotecas padrão
- **pthread**: Biblioteca de threading para sistemas Unix
- **Standard Libraries**: iostream, thread, chrono, vector, string, etc.

### Build Requirements
- **C++ Standard**: C++17 with standard library requirements
- **Compiler Support**: GCC/Clang em sistemas Unix
- **Build System**: Makefile simples para compilação eficiente