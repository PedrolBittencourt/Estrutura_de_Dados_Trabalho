# Estrutura_de_Dados_Trabalho
Repositório para Postagem do Trabalho da Matéria de Estrutura de Dados

Trabalho de Programação da disciplina de Estrutura de Dados, cursada em IFES - Campus Serra, com o orientador Thiago Paixão.

## Integrantes

| Nome | Matrícula |
|------|-----------|
| Pedro Lucas Bittencourt Moraes | 202502bsi0330 |
| Heitor Silva Ribeiro | 202502bsi0054 |

## Descrição do Código
O programa em C postado irá ler os times e as partidas do campeonato de futebol a partir de arquivos de entrada CSV. A partir dessa leitura, o programa vai coletar os resultados de cada partida e apura o desempenho de cada time, monta a tabela de classificação com os times de acordo com os resultados das partidas, imprime o resumo do campeonato, a tabela de classificação e grava a tabela em um arquivo `classificacao.csv`.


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

O programa faz a leitura dos arquivos de entrada, times.csv e partidas.csv da pasta em que são executados e grava a tabela de classificação em um arquivo classificacao.csv que vai ficar na mesma pasta.

## Casos de teste

O arquivo `times.csv` não muda, somente as partidas ocorridas no campeonato. Para realizar o caso de teste de diferentes cenários de partidas ocorridas, basta copiar o arquivo de partidas correspondente para `partidas.csv` e executar o programa. Exemplo: 

```bash
cp partidas_vazio.csv partidas.csv     # campeonato ainda não iniciado com nenhuma partida acontecida.
cp partidas_parcial.csv partidas.csv   # campeonato ainda em andamento com apenas 20 de 45 partidas acontecidas.
cp partidas_completo.csv partidas.csv  # campeonato já finalizado com as 45 de 45 partidas concluídas
./campeonato
```

O `partidas.csv` postado nesse repositório possui o arquivo de entrada 'partidas_completo.csv' copiado. Então, ao executar irá retornar o resumo e classificação do campeonato de acordo com os resultados obtidos nas 45 partidas. 

## Estrutura do repositório

```
.
Makefile
README.md
main.c                      programa principal 
team.h e team.c             TAD Team.
teamlist.h e teamlist.c     TAD TeamList feita com lista duplamente encadeada.
match.h e match.c           TAD Match.
matchlist.h e matchlist.c   TAD MatchList feita com lista encadeada.
leitura.h e leitura.c       Leitura dos arquivos CSV.
resultados.h e resultados.c apuração dos resultados das partidas e criação da classificação.
saida.h e saida.c           Resumo na tela após executar e gravação em um arquivo csv.
times.csv
partidas.csv
```

## Etapas que acontecem no programa

1. **Carga** (`leitura`): Nessa etapa irá acontecer a leitura dos arquivos `times.csv` e `partidas.csv`, ignorando sempre a primeira linha que apresenta o cabeçalho e guarda os dados em listas encadeadas.
2. **Apuração** (`resultados_apurar`): Nessa etapa, irá percorrer todas as partidas lidas e, para cada uma partida, irá registrar o resultado para os dois times que participaram da partida.
3. **Classificação** (`resultados_classificar`): Nessa etapa, será criado uma nova lista para que os times sejam inseridos um a um de forma ordenada.
4. **Relatório** (`saida`): Nessa etapa, irá imprimir a tabela de classificação e o resumo do campeonato e por fim irá gravar em um arquivo `classificacao.csv`.

## Principais TADs

Os TADs são opacos: as `struct` são definidas no `.c` e são acessadas pelas funções declaradas no `.h`.

- **Team**: Na estrutura possui a identificação dos times pelo ID e nome, e estatísticas acumuladas como: vitórias, empates, derrotas, gols marcados e gols sofridos. Oferece `team_register_result`, que registra o resultado de uma partida, e também possui `team_goal_difference` e `team_points`. O saldo de gols e os pontos ganhos não são armazenados e sim são calculados a partir dos demais campos. Além disso, oferece `team_ranks_before`, que fica responsável por implementar os critérios de classificação.
  
- **TeamList**: Estrutura responsável por armazenar a coleção de times implementada com listas duplamente encadeadas com ponteiros para o primeiro e para o último nó e o tamanho que representa a quantidade de times que a lista possui. A lista permite inserir novos times no fim com tl_append, inserção ordenada com tl_insert_ranked, acesso pela posição com tl_get e busca pelo ID do time com tl_find_by_id.

- **Match**: Estrutura de uma partida com os mesmos campos do arquivo `partidas.csv` que são: ID, IDs dos dois times e gols de cada um. Possui `match_goal_margin` que representa a diferença de gols de um time para o outro.

- **MatchList**: Estrutura que representa a coleção de partidas implementada com lista simplesmente encadeada, utilizando ponteiro para o ultimo nó, que torna a inserção no fim O(1), mantendo a ordem do arquivo. Possui `ml_biggest_margin`, que irá devolver a partida com a maior diferença de gols de um time para o outro.

## Principais Decisões

- **Critérios de Classificação**: Os critérios de classificação são os pontos ganhos, a quantidade de vitórias, saldo de gols que o time possui, quantidade de gols marcados e menor ID. A regra fica em um único lugar `team_ranks_before` e nunca haverá um empate total pois nenhum time possui ID igual ao outro.

- **Ordenação por Inserção Ordenada**: Para a inserção ordenada, não é utilizado nenhum algoritmo separado para ordenação. A classificação dos times é uma segunda `TeamList` na qual cada time é inserido já na sua posição correta na classificação, percorrendo a lista até o time que deve ser precedido ser encontrado.

- **Liberação de memória**: A lista de classificação guarda os **mesmos ponteiros** de `Team` da lista original. Por isso existem duas funções diferentes de liberação de memória: `tl_free` que ficou responsável por liberar os nós e os times e `tl_free_shallow` que libera apenas os nós. No fim do programa, a classificação é liberada com `tl_free_shallow` e a lista original com `tl_free`, evitando `free` duplo.
  
- **Campeão ou Líder do Campeonato**: O resumo irá utilizar "Campeão" apenas quando o número de partidas lidas são iguais ao total de partidas do campeonato, calculado como `n * (n - 1) / 2` para `n` times sendo 45 partidas para 10 times, pois cada time vai jogar com todos os outros do campeonato uma única vez. Caso contrário, quando o campeonato ainda não tiver se encerrado, usa "Líder".

- **Empates no resumo**: no melhor ataque e na melhor defesa, a lista já está na ordem da classificação e só se troca o time quando o novo é estritamente melhor, então vale o mais bem classificado. Já para a maior goleada, só se troca a partida quando a diferença é estritamente maior, então vale a primeira do arquivo. Se todas as partidas terminaram empatadas, o resumo informa que não houve goleada.

- **Campeonato não iniciado**: Em caso que nenhuma partida foi lida, o resumo irá trazer apenas a quantidade de partidas e um aviso para o usuário. Assim, a tabela sairá zerada na ordem dos IDs.

- **Alinhamento da tabela**: `printf` com `%-Ns` conta bytes, não caracteres, e "õ" de "ESCorpiões" ocupa 2 bytes. A função `imprimir_nome` (em `saida.c`) conta os bytes de continuação UTF-8 (`10xxxxxx`) e os desconta do tamanho, para completar o preenchimento com o número certo de espaços.

- **Robustez na leitura**: linhas em branco, linhas mal formatadas e finais de linha `\r\n` são tratados. Times com ID repetido e partidas inválidas com time inexistente, os dois times iguais ou até mesmo gols negativos, são ignoradas com um aviso em `stderr`. Falhas de `fopen` e de `malloc` são sempre verificadas na hora, e a memória já alocada é liberada antes de encerrar com código de erro.

- **Modularização**: Cada módulo do programa tem a sua responsabilidade. Os TADs não conhecem os arquivos de entrada e nem a saída na tela; a leitura dos arquivos fica em `leitura`, já a regra do campeonato fica em `resultados` e a apresentação fica em `saida`. O `main.c` apenas encadeia as etapas e libera a memória alocada.
