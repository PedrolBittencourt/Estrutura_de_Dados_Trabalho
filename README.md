# Estrutura_de_Dados_Trabalho
Repositório para Postagem do Trabalho da Matéria de Estrutura de Dados

Trabalho de Programação da disciplina de Estrutura de Dados, cursada em IFES - Campus Serra, com o orientador Thiago Paixão.

## Integrantes

| Nome | MatrÃ­cula |
|------|-----------|
| Pedro Lucas Bittencourt Moraes | 2026bsi0330 |
| Heitor Silva Ribeiro | 2026bsi0054 |

# Descrição do Código
O programa em C postado irá ler os times e as partidas do campeonato de futebol a partir de arquivos de entrada CSV. A partir dessa leitura, coletar os resultados de cada partida e apura o desempenho de cada time, monta a tabela de classificação com os times de acordo com os resultados das partidas, imprime o resumo do campeonato, a tabela de classificação e grava a tabela em um arquivo `classificacao.csv`.


## Como executar o código em C

```bash
make
./campeonato
```
-> Make para compilar o código e ./campeonato para executar.

Para remover os arquivos gerados pelo make file que são os objetos, o arquivo executavel e `classificacao.csv`, basta:

```bash
make clean
```

O programa faz a leitura dos arquivos de entrada, times.csv e partidas.csv da pasta em que são executados e grava a tabela de classificação em um arquivo classivicacao.csv que vai ficar na mesma pasta.

### CenÃ¡rios de teste

O arquivo `times.csv` não muda, somente as partidas ocorridas no campeonato. Para realizar o caso de teste de diferentes cenários de partidas ocorridas, basta copia o arquivo de partidas correspondente para `partidas.csv` e executar o programa. Exemplo: 

```bash
cp partidas_vazio.csv partidas.csv     # campeonato ainda não iniciado com nenhuma partida acontecida.
cp partidas_parcial.csv partidas.csv   # campeonato ainda em andamento com apenas 20 de 45 partidas acontecidas.
cp partidas_completo.csv partidas.csv  # campeonato já finalizado com as 45 de 45 partidas concluidas
./campeonato
```

O `partidas.csv` postado nesse repositório possui o arquivo de entrada 'partidas_completo.csv' copiado. Então, ao executar irá retornar o resumo e classificação do campeonato de acordo com os resultados obtidos nas 45 partidas. 

## Estrutura do repositório

```
.
â”œâ”€â”€ Makefile
â”œâ”€â”€ README.md
â”œâ”€â”€ main.c            programa principal (orquestra as quatro etapas)
â”œâ”€â”€ team.h / team.c           TAD Team
â”œâ”€â”€ teamlist.h / teamlist.c   TAD TeamList (lista duplamente encadeada)
â”œâ”€â”€ match.h / match.c         TAD Match
â”œâ”€â”€ matchlist.h / matchlist.c TAD MatchList (lista encadeada)
â”œâ”€â”€ leitura.h / leitura.c       carga dos arquivos CSV
â”œâ”€â”€ resultados.h / resultados.c apuraÃ§Ã£o e classificaÃ§Ã£o
â”œâ”€â”€ saida.h / saida.c       relatÃ³rio na tela e gravaÃ§Ã£o do CSV
â”œâ”€â”€ times.csv
â””â”€â”€ partidas.csv
```

## Etapas do programa

1. **Carga** (`leitura`): lÃª `times.csv` e `partidas.csv`, ignorando a primeira linha (cabeÃ§alho), e guarda os dados em listas encadeadas.
2. **ApuraÃ§Ã£o** (`resultados_apurar`): percorre as partidas e, para cada uma, registra o resultado nos dois times envolvidos.
3. **ClassificaÃ§Ã£o** (`resultados_classificar`): cria uma nova lista, inserindo os times um a um de forma ordenada.
4. **RelatÃ³rio** (`saida`): imprime a tabela e o resumo do campeonato e grava `classificacao.csv`.

## Principais TADs

Todos os TADs sÃ£o opacos: a `struct` Ã© definida no `.c` e sÃ³ Ã© acessada pelas funÃ§Ãµes declaradas no `.h`.

- **Team**: identificaÃ§Ã£o (ID e nome) e estatÃ­sticas acumuladas (vitÃ³rias, empates, derrotas, gols marcados e gols sofridos). Oferece `team_register_result`, que registra o resultado de uma partida, alÃ©m de `team_goal_difference` e `team_points`. O saldo de gols e os pontos ganhos **nÃ£o sÃ£o armazenados**: sÃ£o sempre calculados a partir dos demais campos. TambÃ©m oferece `team_ranks_before`, que implementa os critÃ©rios de classificaÃ§Ã£o.
- **TeamList**: coleÃ§Ã£o de times implementada com **lista duplamente encadeada**, com ponteiros para o primeiro e para o Ãºltimo nÃ³ e o tamanho. Permite inserÃ§Ã£o no fim (`tl_append`), inserÃ§Ã£o ordenada (`tl_insert_ranked`), acesso por posiÃ§Ã£o (`tl_get`) e busca por ID (`tl_find_by_id`).
- **Match**: uma partida, com os campos do arquivo `partidas.csv` (ID, IDs dos dois times e gols de cada um). Oferece `match_goal_margin`, a diferenÃ§a absoluta de gols.
- **MatchList**: coleÃ§Ã£o de partidas implementada com **lista simplesmente encadeada**, com ponteiro para o Ãºltimo nÃ³, o que torna a inserÃ§Ã£o no fim O(1), mantendo a ordem do arquivo. Oferece `ml_biggest_margin`, que devolve a partida com a maior diferenÃ§a de gols.

## Principais decisÃµes de implementaÃ§Ã£o

- **CritÃ©rios de classificaÃ§Ã£o**: pontos ganhos, vitÃ³rias, saldo de gols, gols marcados e, por Ãºltimo, menor ID. A regra estÃ¡ em um Ãºnico lugar, `team_ranks_before`, e como o ID Ã© Ãºnico nunca hÃ¡ empate total.
- **OrdenaÃ§Ã£o por inserÃ§Ã£o ordenada**: nÃ£o hÃ¡ algoritmo de ordenaÃ§Ã£o separado. A classificaÃ§Ã£o Ã© uma segunda `TeamList` na qual cada time Ã© inserido na posiÃ§Ã£o correta, percorrendo a lista atÃ© achar o primeiro time que ele deve preceder.
- **LiberaÃ§Ã£o de memÃ³ria**: a lista de classificaÃ§Ã£o guarda os **mesmos ponteiros** de `Team` da lista original. Por isso existem duas funÃ§Ãµes de liberaÃ§Ã£o: `tl_free` libera nÃ³s e times, e `tl_free_shallow` libera apenas os nÃ³s. No fim do programa, a classificaÃ§Ã£o Ã© liberada com `tl_free_shallow` e a lista original com `tl_free`, evitando `free` duplo.
- **CampeÃ£o ou LÃ­der**: o resumo usa "CampeÃ£o" apenas quando o nÃºmero de partidas lidas Ã© igual ao total do campeonato, calculado como `n * (n - 1) / 2` para `n` times (45 para 10 times). Caso contrÃ¡rio, usa "LÃ­der".
- **Empates no resumo**: no melhor ataque e na melhor defesa, a lista jÃ¡ estÃ¡ na ordem da classificaÃ§Ã£o e sÃ³ se troca o time quando o novo Ã© estritamente melhor, entÃ£o vale o mais bem classificado. Na maior goleada, sÃ³ se troca a partida quando a diferenÃ§a Ã© estritamente maior, entÃ£o vale a primeira do arquivo. Se todas as partidas terminaram empatadas, o resumo informa que nÃ£o houve goleada.
- **Campeonato nÃ£o iniciado**: se nenhuma partida foi lida, o resumo traz apenas a quantidade de partidas e um aviso. A tabela sai zerada e, pelo critÃ©rio do menor ID, na ordem dos IDs.
- **Alinhamento da tabela**: `printf` com `%-Ns` conta bytes, nÃ£o caracteres, e "Ãµ" de "ESCorpiÃµes" ocupa 2 bytes. A funÃ§Ã£o `imprimir_nome` (em `saida.c`) conta os bytes de continuaÃ§Ã£o UTF-8 (`10xxxxxx`) e os desconta do tamanho, para completar o preenchimento com o nÃºmero certo de espaÃ§os.
- **Robustez na leitura**: linhas em branco, linhas mal formatadas e finais de linha `\r\n` sÃ£o tratados. Times com ID repetido e partidas invÃ¡lidas (time inexistente, os dois times iguais ou gols negativos) sÃ£o ignorados com um aviso em `stderr`. Falhas de `fopen` e de `malloc` sÃ£o verificadas, e a memÃ³ria jÃ¡ alocada Ã© liberada antes de encerrar com cÃ³digo de erro.
- **ModularizaÃ§Ã£o**: cada mÃ³dulo tem uma responsabilidade clara. Os TADs nÃ£o conhecem arquivos nem a saÃ­da na tela; a leitura estÃ¡ em `leitura`, a regra do campeonato em `resultados` e a apresentaÃ§Ã£o em `saida`. O `main.c` apenas encadeia as etapas e libera a memÃ³ria.
