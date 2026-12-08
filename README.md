# Operação Temporal: Central de Despacho da Rede Elétrica

Projeto final desenvolvido para a disciplina de **Algoritmos e Estruturas de Dados I (AED I)** — Universidade Federal de Pelotas (UFPel).

O sistema simula uma central de despacho de emergências de uma distribuidora de energia elétrica, gerenciando o cadastro de unidades consumidoras (instalações), a priorização de chamados de emergência, o despacho justo de equipes de campo e o registro paginado do histórico de atendimentos.

---

## 1. Estrutura do Projeto

O código foi modularizado em arquivos de cabeçalho (`.h`) e implementação (`.c`), separados por responsabilidade:

```text
central_despacho/
├── instalacao.h / instalacao.c   # Módulo 1: Cadastro de instalações (Árvore AVL)
├── chamado.h / chamado.c         # Módulo 2: Central de chamados (Fila de Prioridade)
├── equipe.h / equipe.c           # Módulo 3: Equipes e despacho (Fila FIFO)
├── historico.h / historico.c     # Módulo 4: Encerramento, histórico e consultas (Lista Duplamente Encadeada)
├── main.c                        # Interface de menu interativo e orquestração dos módulos
├── gerador.c                     # Gerador de massa de dados fictícios para testes
├── Makefile                      # Automação de compilação e limpeza
└── README.md                     # Documentação do projeto
```

---

## 2. Compilação e Execução

O projeto foi desenvolvido em linguagem C e compila sem erros ou avisos utilizando as flags `-Wall -Wextra`.

### Compilando com Makefile (Recomendado)
```bash
make
./programa
```
*(No Windows com MinGW, execute `mingw32-make` e depois `.\programa`.)*

### Compilando manualmente com GCC
```bash
gcc -Wall -Wextra main.c instalacao.c chamado.c equipe.c historico.c -o programa
./programa
```

### Executando com o Gerador de Dados Fictícios
Para testar o sistema automaticamente com instalações, equipes, chamados, despachos e cancelamentos fictícios:

```bash
gcc -Wall -Wextra gerador.c -o gerador
./gerador
./programa < dados_teste.txt
```
*(No PowerShell do Windows: `Get-Content dados_teste.txt | .\programa`)*

### Limpando os arquivos compilados
```bash
make clean
```

---

## 3. Justificativa das Estruturas de Dados

O sistema utiliza **4 estruturas de dados distintas**, implementadas manualmente do zero, escolhidas conforme os requisitos de desempenho e operação de cada módulo:

| Módulo | Estrutura Escolhida | Justificativa Técnica |
| :--- | :--- | :--- |
| **1. Instalações** | **Árvore AVL** | A distribuidora precisa suportar milhões de Unidades Consumidoras (UCs). A Árvore AVL mantém o balanceamento automático através de rotações simples e duplas, garantindo operações de busca, inserção e remoção em tempo $O(\log n)$ mesmo no pior caso. |
| **2. Chamados** | **Fila de Prioridade Ordenada** | Os chamados possuem 3 níveis fixos de urgência (**1:** Fio caído / Risco à vida; **2:** Serviço essencial; **3:** Demais casos). A inserção ordenada garante que o chamado mais urgente esteja sempre no início da fila ($O(1)$ para consultar/despachar o próximo) e preserva estritamente a ordem de chegada (FIFO) em caso de empate. |
| **3. Equipes** | **Fila FIFO (Lista Encadeada)** | Novas equipes entram no final da fila. Quando uma equipe conclui um atendimento, seu nó é movido para o final da lista. Ao despachar, o sistema percorre do início ao fim, garantindo que a equipe disponível há mais tempo tenha sempre preferência. |
| **4. Histórico** | **Lista Duplamente Encadeada** | Mantém ponteiros para o início e para o fim, permitindo inserir chamados concluídos ou cancelados em $O(1)$. Os ponteiros `prox` e `ant` viabilizam a navegação paginada de 5 em 5 registros tanto para avançar quanto para voltar páginas com eficiência. |

---

## 4. Gestão de Memória e Decisões de Projeto

### Alocação Única e Reaproveitamento de Nós
Cada entidade (`Instalacao`, `Chamado` e `Equipe`) é alocada dinamicamente **uma única vez**. Quando um chamado é despachado, o nó é desvinculado da fila da Central e seu ponteiro é atribuído diretamente à equipe (`chamado_atual`). Ao ser concluído ou cancelado, o mesmo ponteiro é encadeado no Histórico. Nenhuma cópia de dados ou realocação (`free`/`malloc`) ocorre durante essas transições.

Ao encerrar o programa (opção `0`), toda a memória alocada na Árvore AVL, na fila de chamados pendentes, na lista de equipes (incluindo eventuais chamados ainda em atendimento) e na lista do histórico é liberada corretamente.

### Decisões de Comportamento
Onde o enunciado deixou espaço para definição do grupo, foram adotadas as seguintes regras:
- **Compatibilidade entre Chamado e Equipe:** Chamados do tipo **Fio caído (1)** exigem obrigatoriamente equipes de **Linha Viva (1)** devido ao risco elétrico. Os demais tipos (**Poste danificado**, **Transformador com defeito** e **Falta de energia**) são atendidos por equipes de **Rede (2)**.
- **Prevenção de Duplicidade:** Não é permitido cadastrar duas instalações com a mesma UC, duas equipes com o mesmo nome, nem abrir um novo chamado para uma UC que já possua chamado pendente ou esteja sem energia em atendimento ativo.
- **Sincronização de Status da Instalação:** Ao abrir um chamado, o status da instalação passa automaticamente para *Sem energia (`0`)*. Ao concluir ou cancelar o chamado, o status retorna automaticamente para *Com energia (`1`)*.
- **Falta de Equipe Compatível:** Caso não haja equipe disponível ou compatível no momento do despacho, o chamado permanece na fila e a central informa o operador sem interromper a execução.
- **Dúvidas levadas ao professor:** Não houve dúvidas pendentes levadas ao professor; as lacunas do enunciado foram resolvidas com as decisões de comportamento acima.

---

## 5. Autor

- **Nome:** Suelen Heling Beduhn
- **Matrícula:** 22202648
