# ProjetoFinal_Estrutura_de_Dados
## Estruturas de Dados em C

Implementações de estruturas de dados em linguagem C, feitas na disciplina de **Estruturas de Dados (EDD)** da Uespi. Cada estrutura fica em um par de arquivos: o `.h` com as declarações e o `.c` com a implementação.

### Estruturas implementadas

| Estrutura | Arquivos | Descrição |
|---|---|---|
| Fila dinâmica | `Fila_Din.c` / `Fila_Din.h` | Fila encadeada, com ponteiros para o início e o fim. |
| Fila de prioridade | `Fila_Prio.c` / `Fila_Prio.h` | Fila em vetor mantido ordenado, com prioridades de 1 a 5. |
| Pilha dinâmica | `PilhaDin.c` / `PilhaDin.h` | Pilha encadeada (LIFO). |
| Lista dinâmica encadeada dupla | `ListaDinEncadDupla.c` / `ListaDinEncadDupla.h` | Lista em que cada elemento aponta para o anterior e o próximo. |
| Árvore binária | `ArvoreBinaria.c` / `ArvoreBinaria.h` | Árvore binária de busca. |
| Tabela hash | `Tabela_Hash.c` / `Tabela_Hash.h` | Tabela de espalhamento. |

O arquivo `Aluno.h` define a `struct aluno`, usada como dado armazenado nas estruturas, e o `main.c` reúne os testes e exemplos de uso.

### Estrutura do projeto

```
edd/
├── Aluno.h
├── ArvoreBinaria.c / .h
├── Fila_Din.c / .h
├── Fila_Prio.c / .h
├── ListaDinEncadDupla.c / .h
├── PilhaDin.c / .h
├── Tabela_Hash.c / .h
├── main.c
├── CMakeLists.txt
└── files/            (arquivos de apoio)
```

### Operações principais

As estruturas seguem o mesmo padrão de funções. Por exemplo, na fila dinâmica:

| Função | O que faz |
|---|---|
| `cria_fila()` | Cria uma fila vazia. |
| `Fila_vazia(fi)` | Informa se a fila está vazia. |
| `insere_Fila(fi, aluno)` | Insere um aluno no final. |
| `consulta_Fila(fi, &aluno)` | Lê o aluno do início, sem remover. |
| `remove_Fila(fi)` | Remove o aluno do início. |
| `libera_Fila(fi)` | Libera toda a memória da fila. |

As funções devolvem `1` em caso de sucesso e `0` em caso de falha (estrutura inexistente, vazia ou sem memória).

### Como compilar e executar

#### Com CMake

```bash
cmake -B build
cmake --build build
./build/edd
```

O nome do executável depende do `CMakeLists.txt`.

#### Com GCC

```bash
gcc main.c ArvoreBinaria.c Fila_Din.c Fila_Prio.c ListaDinEncadDupla.c PilhaDin.c Tabela_Hash.c -o main
./main
```

No Windows, o executável é `main.exe`.

### Requisitos

- Compilador C (GCC, Clang ou MinGW)
- CMake 3.x (opcional)

### Autores

**Francisco Claudinan e João Vitor**
Curso de Ciência da Computação (ou o seu curso) · Uespi

### Observações

Projeto de estudo, feito para fins acadêmicos.
