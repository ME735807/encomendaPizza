/*
 * UDESC - Algoritmos - Trabalho Final
 * Modelo 3: Encomenda de Pizzas
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SABORES     50
#define MAX_ENCOMENDAS 100
#define TAM_SABOR       31   /* 30 caracteres + '\0' */
#define TAM_LINHA      100

/* Colunas da matriz de encomendas */
#define COL_QUANT   0
#define COL_SABOR   1
#define COL_ENTREGA 2

/* ---------- Prototipos: leitura e apoio ---------- */
void lerLinha(char texto[], int tamanho);
int  lerInteiro(const char mensagem[], int *valor);
int  lerPreco(const char mensagem[], float *valor);
int  confirmar(const char mensagem[]);
int  textosIguais(const char a[], const char b[]);
int  lerNomeSabor(char nome[]);
int  buscarSabor(char sabores[][TAM_SABOR], int ativo[][1], const char nome[]);
int  buscarPosicaoLivre(int ativo[][1]);
int  contarSabores(int ativo[][1]);
int  temEncomenda(int encomendas[][3], int totalEncomendas, int codigo);
void mostrarCabecalhoSabores(void);
void mostrarSabor(char sabores[][TAM_SABOR], float precos[][1], int codigo);

/* ---------- Prototipos: opcoes do menu ---------- */
void inserirItem(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1]);
void removerItem(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1],
                 int encomendas[][3], int totalEncomendas);
void listarItens(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1]);
void consultarItem(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1]);
void inserirEncomenda(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1],
                      int encomendas[][3], int *totalEncomendas);
void listarEncomendas(char sabores[][TAM_SABOR], float precos[][1],
                      int encomendas[][3], int totalEncomendas);

/* ================= FUNCAO PRINCIPAL ================= */
int main(void)
{
    /* Matriz 1: nomes. Matriz 2: precos. A linha e o codigo do sabor. */
    char  sabores[MAX_SABORES][TAM_SABOR] = {
        "Marguerita", "Calabresa", "Lombinho", "Frango com Catupiry"
    };
    float precos[MAX_SABORES][1] = { {30.00f}, {33.00f}, {31.50f}, {32.00f} };

    /* Indica se a linha esta em uso: 1 = ativa, 0 = livre ou removida */
    int ativo[MAX_SABORES][1] = { {1}, {1}, {1}, {1} };

    /* Matriz 3: quantidade, codigo do sabor e tipo de entrega */
    int encomendas[MAX_ENCOMENDAS][3] = {0};
    int totalEncomendas = 0;

    int opcao;
    int sair = 0;

    while (!sair) {
        printf("\n========================================\n");
        printf("          PIZZARIA - MENU\n");
        printf("========================================\n");
        printf(" 1) Inserir um item\n");
        printf(" 2) Remover um item\n");
        printf(" 3) Ver listagem completa\n");
        printf(" 4) Consultar um item\n");
        printf(" 5) Inserir encomenda\n");
        printf(" 6) Listar encomendas\n");
        printf(" 7) Sair\n");
        printf("========================================\n");

        if (!lerInteiro("Escolha uma opcao: ", &opcao)) {
            opcao = 0;   /* texto invalido cai no default */
        }

        switch (opcao) {
            case 1:
                inserirItem(sabores, precos, ativo);
                break;
            case 2:
                removerItem(sabores, precos, ativo, encomendas, totalEncomendas);
                break;
            case 3:
                listarItens(sabores, precos, ativo);
                break;
            case 4:
                consultarItem(sabores, precos, ativo);
                break;
            case 5:
                inserirEncomenda(sabores, precos, ativo, encomendas, &totalEncomendas);
                break;
            case 6:
                listarEncomendas(sabores, precos, encomendas, totalEncomendas);
                break;
            case 7:
                sair = confirmar("Todos os dados serao perdidos. Deseja sair? (S/N): ");
                break;
            default:
                printf("\n[AVISO] Opcao invalida. Digite um numero de 1 a 7.\n");
        }
    }

    printf("\nPrograma encerrado. Ate logo!\n");
    return 0;
}

/* ================= LEITURA DE DADOS ================= */

/* Le uma linha inteira, sem o '\n'. Se o texto nao couber no vetor,
   descarta o restante da linha e devolve o vetor cheio. */
void lerLinha(char texto[], int tamanho)
{
    int c;
    int i = 0;

    while ((c = getchar()) != '\n' && c != EOF) {
        if (i < tamanho - 1) {
            texto[i] = (char)c;
            i++;
        }
    }
    texto[i] = '\0';

    /* Fim da entrada: encerra para o menu nao repetir para sempre */
    if (c == EOF && i == 0) {
        printf("\nEntrada encerrada.\n");
        exit(0);
    }
}

/* Retorna 1 se a linha contem somente um numero inteiro */
int lerInteiro(const char mensagem[], int *valor)
{
    char linha[TAM_LINHA];
    char sobra;

    printf("%s", mensagem);
    lerLinha(linha, TAM_LINHA);

    /* sscanf retorna 2 se houver algo depois do numero */
    return strlen(linha) < 10 && sscanf(linha, "%d %c", valor, &sobra) == 1;
}

/* Aceita ponto ou virgula. Retorna 1 se o preco for valido. */
int lerPreco(const char mensagem[], float *valor)
{
    char linha[TAM_LINHA];
    char sobra;
    int i;

    printf("%s", mensagem);
    lerLinha(linha, TAM_LINHA);

    for (i = 0; linha[i] != '\0'; i++) {
        if (linha[i] == ',') {
            linha[i] = '.';
        }
    }

    if (sscanf(linha, "%f %c", valor, &sobra) != 1) {
        return 0;
    }
    /* A negacao tambem rejeita "nan" */
    return (*valor >= 0.01f && *valor <= 10000.0f);
}

/* Repete a pergunta ate receber S ou N. Retorna 1 para S. */
int confirmar(const char mensagem[])
{
    char resposta[TAM_LINHA];

    while (1) {
        printf("%s", mensagem);
        lerLinha(resposta, TAM_LINHA);

        if (textosIguais(resposta, "S")) {
            return 1;
        }
        if (textosIguais(resposta, "N")) {
            return 0;
        }
        printf("[AVISO] Responda apenas com S ou N.\n");
    }
}

/* ================= FUNCOES DE APOIO ================= */

/* Compara textos ignorando maiusculas e minusculas */
int textosIguais(const char a[], const char b[])
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];   /* verdadeiro se os dois terminaram juntos */
}

/* Le o nome de um sabor, remove espacos das pontas e valida o tamanho */
int lerNomeSabor(char nome[])
{
    char linha[TAM_LINHA];
    int inicio = 0;
    int fim;

    printf("Nome do sabor: ");
    lerLinha(linha, TAM_LINHA);

    while (isspace((unsigned char)linha[inicio])) {
        inicio++;
    }
    fim = (int)strlen(linha);
    while (fim > inicio && isspace((unsigned char)linha[fim - 1])) {
        fim--;
    }
    linha[fim] = '\0';

    if (fim == inicio) {
        printf("\n[AVISO] O nome nao pode ficar vazio.\n");
        return 0;
    }
    if (fim - inicio >= TAM_SABOR) {
        printf("\n[AVISO] Use no maximo %d caracteres.\n", TAM_SABOR - 1);
        return 0;
    }

    strcpy(nome, linha + inicio);
    return 1;
}

/* Retorna o codigo do sabor ativo, ou -1 se nao existir */
int buscarSabor(char sabores[][TAM_SABOR], int ativo[][1], const char nome[])
{
    int i;

    for (i = 0; i < MAX_SABORES; i++) {
        if (ativo[i][0] && textosIguais(sabores[i], nome)) {
            return i;
        }
    }
    return -1;
}

/* Retorna a primeira linha livre, ou -1 se o cadastro estiver cheio */
int buscarPosicaoLivre(int ativo[][1])
{
    int i;

    for (i = 0; i < MAX_SABORES; i++) {
        if (!ativo[i][0]) {
            return i;
        }
    }
    return -1;
}

int contarSabores(int ativo[][1])
{
    int i;
    int total = 0;

    for (i = 0; i < MAX_SABORES; i++) {
        total += ativo[i][0];
    }
    return total;
}

int temEncomenda(int encomendas[][3], int totalEncomendas, int codigo)
{
    int i;

    for (i = 0; i < totalEncomendas; i++) {
        if (encomendas[i][COL_SABOR] == codigo) {
            return 1;
        }
    }
    return 0;
}

void mostrarCabecalhoSabores(void)
{
    printf("%-7s %-30s %12s\n", "Codigo", "Sabor", "Preco (R$)");
    printf("%-7s %-30s %12s\n", "------", "------------------------------",
           "------------");
}

void mostrarSabor(char sabores[][TAM_SABOR], float precos[][1], int codigo)
{
    printf("%-7d %-30s %12.2f\n", codigo, sabores[codigo], precos[codigo][0]);
}

/* ================= OPCOES DO MENU ================= */

/* Opcao 1 */
void inserirItem(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1])
{
    char nome[TAM_SABOR];
    float preco;
    int posicao = buscarPosicaoLivre(ativo);

    printf("\n--- Inserir sabor ---\n");

    if (posicao == -1) {
        printf("[AVISO] O cadastro de sabores esta cheio.\n");
        return;
    }
    if (!lerNomeSabor(nome)) {
        return;
    }
    if (buscarSabor(sabores, ativo, nome) != -1) {
        printf("\n[AVISO] Este sabor ja esta cadastrado.\n");
        return;
    }
    if (!lerPreco("Preco (R$): ", &preco)) {
        printf("\n[AVISO] Preco invalido. Use um valor de 0,01 a 10000.\n");
        return;
    }

    strcpy(sabores[posicao], nome);
    precos[posicao][0] = preco;
    ativo[posicao][0] = 1;

    printf("\n[OK] Sabor cadastrado com o codigo %d.\n", posicao);
}

/* Opcao 2 */
void removerItem(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1],
                 int encomendas[][3], int totalEncomendas)
{
    char nome[TAM_SABOR];
    int codigo;

    printf("\n--- Remover sabor ---\n");

    if (contarSabores(ativo) == 0) {
        printf("[AVISO] Nao ha sabores cadastrados.\n");
        return;
    }

    listarItens(sabores, precos, ativo);

    if (!lerNomeSabor(nome)) {
        return;
    }
    codigo = buscarSabor(sabores, ativo, nome);

    if (codigo == -1) {
        printf("\n[AVISO] Sabor nao cadastrado.\n");
        return;
    }
    if (temEncomenda(encomendas, totalEncomendas, codigo)) {
        printf("\n[AVISO] Este sabor possui encomendas e nao pode ser removido.\n");
        return;
    }
    if (!confirmar("Confirma a remocao? (S/N): ")) {
        printf("\nRemocao cancelada.\n");
        return;
    }

    /* Remocao logica: a linha fica livre para um novo cadastro.
       Os codigos dos outros sabores nao mudam. */
    ativo[codigo][0] = 0;
    printf("\n[OK] Sabor removido.\n");
}

/* Opcao 3 */
void listarItens(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1])
{
    int i;

    if (contarSabores(ativo) == 0) {
        printf("\n[AVISO] Nao ha sabores cadastrados.\n");
        return;
    }

    printf("\nListagem de Sabores Cadastrados\n\n");
    mostrarCabecalhoSabores();

    for (i = 0; i < MAX_SABORES; i++) {
        if (ativo[i][0]) {
            mostrarSabor(sabores, precos, i);
        }
    }
}

/* Opcao 4 */
void consultarItem(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1])
{
    char nome[TAM_SABOR];
    int codigo;

    printf("\n--- Consultar sabor ---\n");

    if (!lerNomeSabor(nome)) {
        return;
    }
    codigo = buscarSabor(sabores, ativo, nome);

    if (codigo == -1) {
        printf("\n[AVISO] Sabor nao cadastrado.\n");
        return;
    }

    printf("\n");
    mostrarCabecalhoSabores();
    mostrarSabor(sabores, precos, codigo);
}

/* Opcao 5 */
void inserirEncomenda(char sabores[][TAM_SABOR], float precos[][1], int ativo[][1],
                      int encomendas[][3], int *totalEncomendas)
{
    int quantidade, codigo, entrega;

    printf("\n--- Inserir encomenda ---\n");

    if (contarSabores(ativo) == 0) {
        printf("[AVISO] Cadastre um sabor antes de fazer a encomenda.\n");
        return;
    }
    if (*totalEncomendas >= MAX_ENCOMENDAS) {
        printf("[AVISO] O cadastro de encomendas esta cheio.\n");
        return;
    }

    listarItens(sabores, precos, ativo);

    /* A ordem dos testes impede acessar a matriz com indice invalido */
    if (!lerInteiro("\nCodigo do sabor: ", &codigo) ||
        codigo < 0 || codigo >= MAX_SABORES || !ativo[codigo][0]) {
        printf("\n[AVISO] Sabor inexistente.\n");
        return;
    }
    if (!lerInteiro("Quantidade de pizzas: ", &quantidade) || quantidade < 1) {
        printf("\n[AVISO] Quantidade invalida. O minimo e 1.\n");
        return;
    }
    if (!lerInteiro("Tipo (1 = Entrega, 2 = Balcao): ", &entrega) ||
        (entrega != 1 && entrega != 2)) {
        printf("\n[AVISO] Tipo invalido. Digite 1 ou 2.\n");
        return;
    }

    encomendas[*totalEncomendas][COL_QUANT] = quantidade;
    encomendas[*totalEncomendas][COL_SABOR] = codigo;
    encomendas[*totalEncomendas][COL_ENTREGA] = entrega;
    (*totalEncomendas)++;

    printf("\n[OK] Encomenda registrada. Total: R$ %.2f\n",
           quantidade * precos[codigo][0]);
}

/* Opcao 6 */
void listarEncomendas(char sabores[][TAM_SABOR], float precos[][1],
                      int encomendas[][3], int totalEncomendas)
{
    int i, quantidade, codigo;
    float total;
    double faturamento = 0.0;

    if (totalEncomendas == 0) {
        printf("\n[AVISO] Nao ha encomendas cadastradas.\n");
        return;
    }

    printf("\nListagem de Pizzas Encomendadas\n\n");
    printf("%-13s %-30s %14s %14s  %s\n",
           "Nr. de pizzas", "Sabor", "Valor Unit.", "Valor Total", "Entrega/Balcao");
    printf("%-13s %-30s %14s %14s  %s\n",
           "-------------", "------------------------------",
           "--------------", "--------------", "--------------");

    for (i = 0; i < totalEncomendas; i++) {
        quantidade = encomendas[i][COL_QUANT];
        codigo = encomendas[i][COL_SABOR];
        total = quantidade * precos[codigo][0];
        faturamento += total;

        printf("%-13d %-30s %14.2f %14.2f  %s\n",
               quantidade, sabores[codigo], precos[codigo][0], total,
               encomendas[i][COL_ENTREGA] == 1 ? "Entrega" : "Balcao");
    }

    /* Funcionalidade extra */
    printf("\nValor total das encomendas: R$ %.2f\n", faturamento);
}