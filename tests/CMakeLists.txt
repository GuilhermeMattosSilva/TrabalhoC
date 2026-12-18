# Um programa de testes por modulo. Para acrescentar outro, criar
# tst_nome.cpp e juntar "nome" a esta lista.
foreach(modulo modelos plantel contratos mercado financas olheiros jogo dados)
    qt_add_executable(tst_${modulo} tst_${modulo}.cpp)
    target_link_libraries(tst_${modulo} PRIVATE nucleo Qt::Test)
    add_test(NAME tst_${modulo} COMMAND tst_${modulo})
endforeach()
