#include "stdio.h"
#include "stdlib.h"
#include "bitlib_adb.h"

Leitor* cria_Leitor(char* nome_arq)
{
    Leitor* ret = (Leitor*)malloc(sizeof(Leitor));
    if (ret)
    {
        (ret -> arquivo) = fopen(nome_arq, "rb+");
        if (!ret -> arquivo)
            (ret -> arquivo) = fopen(nome_arq, "wb+");
        if (!ret -> arquivo)
            return PTR_NULO;
        (ret -> bit_at) = -1;
        int i;
        for (i = 0 ; nome_arq[i] != '\0' ; i++)
            (ret -> nome_arquivo)[i] = nome_arq[i];
        (ret -> nome_arquivo)[i] = nome_arq[i];
        (ret -> bits_escritos) = BIT_0;
        return ret;
    }
    return PTR_NULO;
}
void libera_Leitor(Leitor* le)
{
    if (le -> bit_at > -1 && le -> bits_escritos == BIT_1)
    {
        while (le -> bit_at > -1)
            escreve_bit(le, BIT_0);
    }
    fclose((FILE*)(le -> arquivo));
    free(le);
}
int le_bit(Leitor* le)
{
    if (le -> bit_at < 0)
    {
        int prox_byte = fgetc((FILE*)(le -> arquivo));
        if (prox_byte == EOF)
            return EOF;
        (le -> byte_at)++;
        for (int i = 0 ; i < 8 ; i++)
        {
            (le -> bits_byte)[i] = (prox_byte & BIT_1);
            prox_byte >>= 1;
        }
        (le -> bit_at) = 7;
    }
    int ret = (le -> bits_byte)[le -> bit_at];
    (le -> bit_at)--;
    return ret;
    
}
int le_byte(Leitor* le)
{
    if (le -> bit_at < 0)
    {
        int prox_byte = fgetc((FILE*)(le -> arquivo));
        if (prox_byte != EOF)
            (le -> byte_at)++;
        return prox_byte;
    }
    else
    {
        char prox_byte = 0x00;
        for (int i = 0 ; i < 8 ; i++)
        {
            int bit_lido = le_bit(le);
            if (bit_lido == EOF)
                return EOF;
            prox_byte <<= 1;
            prox_byte |= bit_lido;
        }
        return prox_byte;
    }
}
unsigned int le_int(Leitor* le)
{
    unsigned int ret = 0;
    for(int i = 0 ; i < 4 ; i++)
    {
        int byte_lido = le_byte(le);
        if (byte_lido == EOF)
            return EOF;
        ret <<= 8;
        ret |= byte_lido;
    }
    return ret;
}
void escreve_bit(Leitor* le, char bit)
{
    if (le -> bit_at < 0)
    {
        int prox_byte = fgetc((FILE*)(le -> arquivo));
        if (prox_byte == EOF)
        {
            prox_byte = BIT_0;
        }
        else
        {
            for (int i = 0 ; i < 8 ; i++)
            {
                (le -> bits_byte)[i] = (prox_byte & BIT_1);
                prox_byte >>= 1;
            }
        }
        (le -> bit_at) = 7;
        (le -> byte_at)++;
    }
    (le -> bits_byte)[le -> bit_at] = (bit & BIT_1);
    (le -> bits_escritos) = BIT_1;
    (le -> bit_at)--;
    if ((le -> bit_at) < 0)
    {
        int c = 0x00;
        for (int i = 7 ; i > 0 ; i--)
        {
            c |= (((le -> bits_byte)[i]));
            c <<= 1;
        }
        c |= ((le -> bits_byte)[0]);
        fseek((FILE*)(le->arquivo), (le -> byte_at) - 1, SEEK_SET);
        fputc(c, (le -> arquivo));
    }
}
void escreve_byte(Leitor* le, char byte)
{
    if (le -> bit_at < 0)
    {
        fputc(byte, (FILE*)(le -> arquivo));
        (le -> byte_at)++;
    }
    else
    {
        for (int i = 0 ; i < 8 ; i++)
        {
            // 0x80 = 1000 0000
            escreve_bit(le, ((byte & 0x80) >> 7));
            byte <<= 1;
        }
    }
}
void escreve_int(Leitor* le, unsigned int n)
{
    for (int i = 3; i >= 0; i--)
    {
        unsigned char byte = (n >> (8 * i)) & 0xFF;
        escreve_byte(le, byte);
    }
}
void move_para_bit(Leitor* le, int bit)
{
    if (0 <= bit && bit < 8)
        (le -> bit_at) = bit;
}
void move_para_byte(Leitor* le, long byte)
{
    if (le -> bits_escritos == BIT_1)
    {
        int c = 0x00;
        for (int i = 7 ; i > 0 ; i--)
        {
            c |= ((le -> bits_byte)[i]);
            c <<= 1;
        }
        c |= ((le -> bits_byte)[0]);
        fseek((FILE*)(le->arquivo), - 1 , SEEK_CUR);
        fputc(c, (le -> arquivo));

        le -> bits_escritos = BIT_0;
    }
    fseek((FILE*)(le->arquivo), byte - 1, SEEK_SET);
    (le -> byte_at) = byte - 1; 
    (le -> bit_at) = byte - 1;
}