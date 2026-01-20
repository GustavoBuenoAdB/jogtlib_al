/**
 * @file bitlib_adb.h
 * @brief Biblioteca de operações bit a bit do Alicate.
 * 
 * Esta biblioteca é uma camada de abstração sobre a estrutura FILE da <stdio.h>,
 * contendo renomeações de funções básicas e adição de operações de leitura,
 * escrita e movimentação bit a bit.
 * 
 * O objetivo principal é facilitar manipulações bit a bit para tarefas que exigem
 * escovação de bits, como compactações, construção de formatos de arquivos e
 * operações criptográficas.
 * 
 * @author Gustavo_Bueno_AdB
 * @date 17/06/2025
 * @version 1.0
 */

#ifndef BITLIB_ADB_H
#define BITLIB_ADB_H

#define BIT_0 0x00 
#define BIT_1 0x01

#ifndef PTR_NULO
#define PTR_NULO ((void*) 0)
#endif

/**
* @struct Leitor
* @brief Estrutura de um Iterador sobre um arquivo.
* 
* Armazena informações importantes e necessárias para a manipulação do arquivo
* 
* Contém:
* 
*  - (`arquivo`): O ponteiro para o FILE aberto.
* 
*  - (`byte_at`): A posição atual do Iterador.
* 
*  - (`bit_at`): Em qual dos bits do byte esta o Iterador de [7 - 0].
* 
*  - (`bits_byte`): Vetor de bits do Byte atual, (bits_byte[n] representa o bit 2ⁿ)
* 
*  - (`nome_arquivo`): O nome do arquivo aberto pelo Iterador.
* 
*  - (`bits_escritos`): Flag que indica se os bits de um byte foram ou não modificados.
*/
typedef struct Leitor {

    void* arquivo;
    long byte_at;
    int bit_at;
    char bits_byte[8];
    char nome_arquivo[256];
    char bits_escritos;

} Leitor;

 /**
 * @brief Cria um Leitor de arquivo.
 * 
 * aloca dinamicamente e inicializa as variavel de um Leitor, já abrindo o arquivo em modo "rb+"
 * 
 * @param nome_arq string que contem o nome ou caminho do arquivo (não pode ser maior do que 256 char).
 * @return (`Leitor*`) - o ponteiro para o Leitor alocado e inicializado, ou PTR_NULO caso a alocação tenha falhado.
 */
Leitor* cria_Leitor(char* nome_arq);
 
 /**
 * @brief Libera um Leitor.
 * 
 * desaloca um Leitor depois de salvar suas alterações e fechar o arquivo que ele tinha aberto.
 * @note caso o Leitor tenha modificações de bits que não completem 1 byte ao fim do arquivo,
 * serão adicionados bits 0(s) até que se complete o byte.
 * 
 * @param le Ponteiro para o Leitor que deseja desalocar.
 */
void libera_Leitor(Leitor* le);
 /**
 * @brief Lê o proximo bit.
 * 
 * Lê o bit indicado pelo par `byte_at` e `bit_at` do Leitor.
 * @warning Alterar manualmente os valores de `byte_at` e `bit_at` pode ocasionar comportamento 
 * indevido, utilize as funções `move_para_byte()` e `move_para_bit()`.
 * 
 * @param le Ponteiro para o Leitor do arquivo.
 * @return (`int`) - O valor das macros BIT_0, BIT_1 ou EOF (-1, caso o arquivo tenha chegado ao fim).
 */
int le_bit(Leitor* le);
 /**
 * @brief Lê o proximo byte.
 * 
 * Le os proximos 8 bits indicados a partir do par `byte_at` e `bit_at` do Leitor.
 * @warning Alterar manualmente os valores de `byte_at` e `bit_at` pode ocasionar comportamento 
 * indevido, utilize as funções `move_para_byte()` e `move_para_bit()`.
 * 
 * @param le Ponteiro para o Leitor do arquivo.
 * @return (`int`) - Um char entre [0 - 255] ou EOF (-1, caso o arquivo tenha chegado ao fim).
 */
int le_byte(Leitor* le);
 /**
 * @brief Lê o proximo int
 * 
 * Le os proximos 4 bytes indicados a partir do par `byte_at` e `bit_at` do Leitor e os concatena 
 * como um int escrito em big endian (lido do byte mais significativo para o menos significativo).
 * @warning Alterar manualmente os valores de `byte_at` e `bit_at` pode ocasionar comportamento 
 * indevido, utilize as funções `move_para_byte()` e `move_para_bit()`.
 * 
 * @param le Ponteiro para o Leitor do arquivo.
 * @return (`unsigned int`) - Um inteiro de 4 bytes.
 */
unsigned int le_int(Leitor* le);
 /**
 * @brief Escreve um bit.
 * 
 * Escreve no bit indicado pelo par `byte_at` e `bit_at` do Leitor.
 * @warning Alterar manualmente os valores de `byte_at` e `bit_at` pode ocasionar comportamento 
 * indevido, utilize as funções `move_para_byte()` e `move_para_bit()`.
 * 
 * @param le Ponteiro para o Leitor do arquivo.
 * @param bit O bit que deve ser escrito (Somente o bit menos significativo do byte será considerado)
 */
void escreve_bit(Leitor* le, char bit);
 /**
 * @brief Escreve um byte.
 * 
 * Escreve nos proximos 8 bits indicados a partir do par `byte_at` e `bit_at` do Leitor.
 * @warning Alterar manualmente os valores de `byte_at` e `bit_at` pode ocasionar comportamento 
 * indevido, utilize as funções `move_para_byte()` e `move_para_bit()`.
 * 
 * @param le Ponteiro para o Leitor do arquivo.
 * @param byte O byte que deve ser escrito.
 */
void escreve_byte(Leitor* le, char byte);
 /**
 * @brief Escreve um int.
 * 
 * Escreve nos proximos 4 bytes indicados a partir do par `byte_at` e `bit_at` do Leitor.
 * @warning Alterar manualmente os valores de `byte_at` e `bit_at` pode ocasionar comportamento 
 * indevido, utilize as funções `move_para_byte()` e `move_para_bit()`.
 * 
 * @param le Ponteiro para o Leitor do arquivo.
 * @param n O int que deve ser escrito.
 */
void escreve_int(Leitor* le, unsigned int n);
 /**
 * @brief Troca o valor de 'bit_at'.
 * 
 * Muda o valor do bit atual dentro do byte atual sem altera-lo.
 * 
 * @param le Ponteiro para o Leitor do arquivo.
 * @param bit Um valor entre [7 - 0], a posição [n] equivale ao bit 2^n.
 */
void move_para_bit(Leitor* le, int bit);
 /**
 * @brief Troca o valor de 'byte_at'.
 * 
 * Muda o valor do byte atual para qualquer byte dentro do arquivo.
 * 
 * @param le Ponteiro para o Leitor do arquivo.
 * @param byte A posição do byte que deseja ir no arquivo a partir do primeiro.
 */
void move_para_byte(Leitor* le, long byte);

#endif