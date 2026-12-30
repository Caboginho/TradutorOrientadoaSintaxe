#include <iostream> 
#include <cctype>   
#include <string>   

using namespace std;

// Enumera todos os tipos de token que o scanner pode reconhecer.
enum TokenType {
    NUM,    // Token para numeros inteiros.
    ID,     // Token para identificadores.
    PLUS,   // Token para '+'.
    MINUS,  // Token para '-'.
    MUL,    // Token para '*'.
    DIV,    // Token para '/'.
    LPAREN, // Token para '('.
    RPAREN, // Token para ')'.
    END,    // Token para fim da linha de entrada.
    INVALID // Token para caractere invalido.
};

// Estrutura que representa um token reconhecido pelo scanner.
struct Token {
    TokenType type; // Guarda a categoria do token.
    string lexeme;  // Guarda o texto original do token.
};

// Classe responsavel por fazer analise lexica, sintatica e a traducao para pos-fixa.
class Parser {
private:
    string input;   // Guarda a expressao atual que sera analisada.
    size_t pos;     // Marca a posicao atual de leitura dentro da string.
    Token lookahead; // Guarda o token atual visivel para o parser.

public:
    // Construtor que recebe uma linha e ja inicializa o primeiro token.
    Parser(const string& source) : input(source), pos(0) {
        nextToken(); // Carrega o primeiro token da entrada.
    }

    // Le o proximo token da string de entrada.
    void nextToken() {
        // Ignora espacos em branco antes do proximo token.
        while (pos < input.size() && isspace(static_cast<unsigned char>(input[pos]))) {
            pos++; // Avanca enquanto encontrar espacos.
        }

        // Se nao ha mais caracteres, sinaliza fim da entrada.
        if (pos >= input.size()) {
            lookahead = {END, ""}; // Define o token especial de fim.
            return; // Encerra a funcao.
        }

        char c = input[pos++]; // Le o caractere atual e avanca a posicao.

        // Se o primeiro caractere for digito, reconhece um numero inteiro.
        if (isdigit(static_cast<unsigned char>(c))) {
            string num(1, c); // Inicia o lexema do numero com o primeiro digito.

            // Continua acumulando digitos consecutivos.
            while (pos < input.size() && isdigit(static_cast<unsigned char>(input[pos]))) {
                num += input[pos++]; // Concatena o proximo digito e avanca.
            }

            lookahead = {NUM, num}; // Registra o token numero encontrado.
        }
        // Se o primeiro caractere for letra, reconhece um identificador.
        else if (isalpha(static_cast<unsigned char>(c))) {
            string id(1, c); // Inicia o lexema do identificador com a primeira letra.

            // Continua acumulando letras ou digitos.
            while (pos < input.size() && isalnum(static_cast<unsigned char>(input[pos]))) {
                id += input[pos++]; // Concatena o proximo caractere valido e avanca.
            }

            lookahead = {ID, id}; // Registra o token identificador encontrado.
        }
        // Caso contrario, tenta reconhecer operadores e parenteses.
        else {
            switch (c) {
                case '+': lookahead = {PLUS, "+"}; break;   // Reconhece soma.
                case '-': lookahead = {MINUS, "-"}; break;  // Reconhece subtracao.
                case '*': lookahead = {MUL, "*"}; break;    // Reconhece multiplicacao.
                case '/': lookahead = {DIV, "/"}; break;    // Reconhece divisao.
                case '(': lookahead = {LPAREN, "("}; break; // Reconhece parentese esquerdo.
                case ')': lookahead = {RPAREN, ")"}; break; // Reconhece parentese direito.
                default:  lookahead = {INVALID, string(1, c)}; // Marca qualquer outro caractere como invalido.
            }
        }
    }

    // Verifica se o token atual eh o esperado e, se for, avanca.
    void match(TokenType t) {
        if (lookahead.type == t) { // Confere se o token atual corresponde ao esperado.
            nextToken(); // Consome o token atual e le o proximo.
        } else {
            error("Token inesperado: " + lookahead.lexeme); // Dispara erro se houver incompatibilidade.
        }
    }

    // Exibe uma mensagem de erro sintatico e encerra o programa.
    void error(const string& msg) {
        cout << "Erro de sintaxe: " << msg << endl; // Mostra a causa do erro.
        exit(1); // Finaliza a execucao imediatamente.
    }

    // Implementa a regra expr -> term rexpr.
    void expr() {
        term();  // Analisa o primeiro termo da expressao.
        rexpr(); // Analisa o restante da expressao com + ou -.
    }

    // Funcao principal de analise de uma linha completa.
    void parse() {
        expr(); // Inicia a analise pela regra inicial da gramatica.

        // Ao final, nao deve sobrar nenhum token alem do fim da linha.
        if (lookahead.type != END) {
            error("Token inesperado: " + lookahead.lexeme); // Acusa sobra de token invalida.
        }
    }

    // Implementa a regra rexpr -> + term {print} rexpr | - term {print} rexpr | e.
    void rexpr() {
        // Continua enquanto houver operadores de soma ou subtracao.
        while (lookahead.type == PLUS || lookahead.type == MINUS) {
            TokenType op = lookahead.type; // Guarda o operador atual para imprimir depois.

            match(op); // Consome o operador.
            term();    // Analisa o termo seguinte.

            // Imprime o operador apos os operandos para gerar a forma pos-fixa.
            if (op == PLUS) cout << "+ ";
            else cout << "- ";
        }
    }

    // Implementa a regra term -> factor rterm.
    void term() {
        factor(); // Analisa o primeiro fator do termo.
        rterm();  // Analisa o restante do termo com * ou /.
    }

    // Implementa a regra rterm -> * factor {print} rterm | / factor {print} rterm | e.
    void rterm() {
        // Continua enquanto houver operadores de multiplicacao ou divisao.
        while (lookahead.type == MUL || lookahead.type == DIV) {
            TokenType op = lookahead.type; // Guarda o operador atual para imprimir depois.

            match(op);  // Consome o operador.
            factor();   // Analisa o fator seguinte.

            // Imprime o operador apos os operandos para gerar a forma pos-fixa.
            if (op == MUL) cout << "* ";
            else cout << "/ ";
        }
    }

    // Implementa a regra factor -> ( expr ) | num | id.
    void factor() {
        if (lookahead.type == LPAREN) { // Se encontrar '(', espera uma expressao entre parenteses.
            match(LPAREN); // Consome o parentese esquerdo.
            expr();        // Analisa a expressao interna.
            match(RPAREN); // Exige e consome o parentese direito.
        }
        else if (lookahead.type == NUM) { // Se encontrar numero, imprime o operando.
            cout << lookahead.lexeme << " "; // Envia o numero para a saida pos-fixa.
            match(NUM); // Consome o token numero.
        }
        else if (lookahead.type == ID) { // Se encontrar identificador, imprime o operando.
            cout << lookahead.lexeme << " "; // Envia o identificador para a saida pos-fixa.
            match(ID); // Consome o token identificador.
        }
        else {
            error("Esperado numero, identificador ou '('"); // Sinaliza erro para qualquer outro caso.
        }
    }
};

// Funcao principal do programa.
int main() {
    string line; // Guarda cada linha digitada pelo usuario.

    // Le a entrada linha por linha ate EOF.
    while (getline(cin, line)) {
        // Ignora linhas vazias ou contendo apenas espacos.
        if (line.find_first_not_of(" \t\r") == string::npos) {
            continue; // Passa para a proxima leitura.
        }

        Parser p(line); // Cria um parser para a linha atual.
        p.parse();      // Analisa a expressao e imprime a forma pos-fixa.
        cout << endl;   // Finaliza a saida da expressao atual.
    }

    return 0; 
}
