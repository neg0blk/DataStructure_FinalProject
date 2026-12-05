cmake_minimum_required(VERSION 4.1)
project(edd C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(edd
        Aluno.h
        main.c
        PilhaDin.c
        PilhaDin.h
        ListaDinEncadDupla.h
        ListaDinEncadDupla.c
        ArvoreBinaria.h
        ArvoreBinaria.c
        Fila_Prio.c
        Fila_Prio.h
        Fila_Din.c
        Fila_Din.h
        Tabela_Hash.c
        Tabela_Hash.h)
