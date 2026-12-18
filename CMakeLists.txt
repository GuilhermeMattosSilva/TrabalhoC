cmake_minimum_required(VERSION 3.19)
project(TrabalhoC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Test)

qt_standard_project_setup()

# Modelos, regras e gravacao, sem interface grafica.
# Ficam numa biblioteca para serem usados pela aplicacao e pelos testes.
qt_add_library(nucleo STATIC
    src/models/Tipos.h
    src/models/Jogador.h
    src/models/Jogador.cpp
    src/models/Clube.h
    src/models/Clube.cpp
    src/models/Contrato.h
    src/models/Contrato.cpp
    src/models/Transferencia.h
    src/models/Emprestimo.h
    src/models/Emprestimo.cpp
    src/models/MovimentoFinanceiro.h
    src/models/Financas.h
    src/models/Financas.cpp
    src/models/Olheiro.h
    src/models/Olheiro.cpp
    src/models/RelatorioOlheiro.h
    src/models/RelatorioOlheiro.cpp
    src/services/Resultado.h
    src/services/GestorPlantel.h
    src/services/GestorPlantel.cpp
    src/services/GestorContratos.h
    src/services/GestorContratos.cpp
    src/services/GestorFinancas.h
    src/services/GestorFinancas.cpp
    src/services/GestorMercado.h
    src/services/GestorMercado.cpp
    src/services/GestorOlheiros.h
    src/services/GestorOlheiros.cpp
    src/services/Jogo.h
    src/services/Jogo.cpp
    src/services/DadosIniciais.h
    src/services/DadosIniciais.cpp
    src/data/AuxiliarJson.h
    src/data/ConversorPlantel.h
    src/data/ConversorPlantel.cpp
    src/data/ConversorMercado.h
    src/data/ConversorMercado.cpp
    src/data/ConversorFinancas.h
    src/data/ConversorFinancas.cpp
    src/data/GestorDados.h
    src/data/GestorDados.cpp
)
target_include_directories(nucleo PUBLIC src)
target_link_libraries(nucleo PUBLIC Qt::Core)

qt_add_executable(TrabalhoC
    WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/ui/mainwindow.cpp
    src/ui/mainwindow.h
    src/ui/mainwindow.ui
    src/ui/Pagina.h
    src/ui/Pagina.cpp
    src/ui/Componentes.h
    src/ui/Componentes.cpp
    # Pessoa 1
    src/ui/plantel/PaginaPlantel.h
    src/ui/plantel/PaginaPlantel.cpp
    src/ui/plantel/DialogoJogador.h
    src/ui/plantel/DialogoJogador.cpp
    src/ui/plantel/DialogoContrato.h
    src/ui/plantel/DialogoContrato.cpp
    src/ui/plantel/PaginaContratos.h
    src/ui/plantel/PaginaContratos.cpp
    # Pessoa 2
    src/ui/mercado/PaginaMercado.h
    src/ui/mercado/PaginaMercado.cpp
    src/ui/mercado/DialogoEmprestimo.h
    src/ui/mercado/DialogoEmprestimo.cpp
    # Pessoa 3
    src/ui/financas/PaginaDashboard.h
    src/ui/financas/PaginaDashboard.cpp
    src/ui/financas/PaginaOlheiros.h
    src/ui/financas/PaginaOlheiros.cpp
)
target_link_libraries(TrabalhoC
    PRIVATE
        nucleo
        Qt::Widgets
)

enable_testing()
add_subdirectory(tests)

install(TARGETS TrabalhoC
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET TrabalhoC
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
