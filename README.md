# Mini Sistema de Ranking de Jogadores

- **Nome do aluno:** Juan Carlos Simões Soares
- **Data:** 15/06/2026
- **Disciplina:** Estruturas de Dados

---

## Descrição do Desafio

Desenvolvimento de um sistema em linguagem C para controlar jogadores e suas pontuações, utilizando estruturas de dados (struct), vetores de structs e funções.

O sistema oferece as seguintes funcionalidades:

| # | Funcionalidade |
|---|----------------|
| 1 | Cadastrar jogador (com verificação de ID duplicado) |
| 2 | Listar todos os jogadores |
| 3 | Buscar jogador por ID |
| 4 | Ordenar ranking por pontuação (decrescente) |
| 5 | Exibir campeão (maior pontuação) |
| 6 | Exibir média de pontuação *(extra)* |
| 7 | Listar jogadores acima da média *(extra)* |
| 0 | Sair (salva dados automaticamente) |

### Extras implementados

- ✅ Impede cadastro de IDs duplicados
- ✅ Salva dados em arquivo `jogadores.txt` ao sair
- ✅ Carrega dados do arquivo ao iniciar
- ✅ Exibe média de pontuação
- ✅ Lista jogadores acima da média

---

## Como Compilar

### Linux / macOS

```bash
gcc main.c -o ranking
```

### Windows (com GCC/MinGW instalado)

```cmd
gcc main.c -o ranking.exe
```

---

## Como Executar

### Linux / macOS

```bash
./ranking
```

### Windows

```cmd
ranking.exe
```

---

## Exemplo Completo

```bash
# Compilar
gcc main.c -o ranking

# Executar
./ranking
```

**Saída esperada (menu principal):**

```
  ================================================
       SISTEMA DE RANKING DE JOGADORES
  ================================================

  Jogadores cadastrados: 0 / 20

  1 - Cadastrar jogador
  2 - Listar jogadores
  3 - Buscar jogador por ID
  4 - Ordenar ranking por pontuacao
  5 - Exibir campeao
  6 - Exibir media de pontuacao
  7 - Listar jogadores acima da media
  0 - Sair

  Escolha uma opcao:
```

---

## Estrutura de Dados

```c
typedef struct {
    int  id;
    char nome[50];
    int  pontos;
} Jogador;
```

## Estrutura do Repositório

```
DesafioEstruturasC/
├── main.c          # Código-fonte principal
└── README.md       # Este arquivo
```

> **Nota:** o arquivo `jogadores.txt` é gerado automaticamente ao sair do programa e recarregado na próxima execução.
