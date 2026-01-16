#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define Str_Size 30
#define Question_Size 10000
#define Max 100000

int randNumber();
void randQuestion(FILE *, int, int *, int *, int *);
void questionValue(int *);
void moneyCollect(int *, int *, int *, char *, char *);

typedef struct
{
    char name[Str_Size];
    char lastName[Str_Size];
    int account;
} Yarismacilar;

typedef struct
{
    int sira;
    int zorluk;
    char soru[Question_Size];
    char cevap1[Question_Size];
    char cevap2[Question_Size];
    char cevap3[Question_Size];
    char cevap4[Question_Size];
    char dogruCevap;
    int sayi;
} Sorular;

int main()
{
    int kasa;
    int a = 0;// yanlış doğru çekilme durumları için
    int b = 1;//Zorluk seviyesi.
    int jokerHak = 1; // Çift cevap jokeri hakkı
    Sorular sorular;
    srand(time(NULL));
    int num;
    num = randNumber();
    FILE *fptr = fopen("sorular.txt", "r");

    if (fptr == NULL)
    {
        printf("Sorular dosyasi acilamadi.\n");
        return 1;
    }

    char name[Str_Size];
    char lastName[Str_Size];

    printf("Adinizi giriniz: ");
    scanf("%s", name);
    printf("Soyadinizi giriniz: ");
    scanf("%s", lastName);

    while (1)
    {
        if (a == 0 && b != 13)
        {
            questionValue(&b);
            randQuestion(fptr, num, &a, &b, &jokerHak);
        }
        else
        {
            moneyCollect(&a, &b, &kasa, name, lastName);
            break;
        }
    }

    fclose(fptr);

    return 0;
}

int randNumber()
{
    int num = rand() % 1920;
    return num;
}

void randQuestion(FILE *fptr, int num, int *a, int *b, int *jokerHak)//Rastgele seçilen bir soruyu ekrana yazdırır ve cevabın doğruluğunu kontrol eder.
{
    
    char answer[50];
    char dogru[50]; // Dogru cevabi tutacak
    rewind(fptr);
    char satir[Max];

    int lineCounter = 0;
    while (fgets(satir, Max, fptr) != NULL)
    {
        if (lineCounter == num)
        {
            char *token = strtok(satir, ",");//Satırdaki veriler virgülle ayrılmıştır ve strtok fonksiyonu ile bu veriler ayrıştırılır.
            int j = 0;
            int difficulty = 0;

            while (token != NULL)
            {
                if (j == 1)
                {
                    difficulty = atoi(token);
                    if (difficulty != *b)
                    {
                        // Eğer zorluk beklenen zorluk değilse, yeni bir rastgele soru seç
                        num = randNumber();
                        randQuestion(fptr, num, a, b, jokerHak);
                        return;
                    }
                }
                else if (j == 2)//SORU.
                {
                    printf("%s\n", token);
                }
                else if (j == 3)//A
                {
                    printf("A:%s\n", token);
                }
                else if (j == 4)//B
                {
                    printf("B:%s\n", token);
                }
                else if (j == 5)//C
                {
                    printf("C:%s\n", token);
                }
                else if (j == 6)//D
                {
                    printf("D:%s\n", token);
                }
                else if (j == 7)//Dogru cevap.
                {
                    strcpy(dogru, token);
                }
                token = strtok(NULL, ",");
                j++;
            }

            printf("Cekilmek istiyorsaniz 0 yazin\n");
            printf("Joker kullanmak icin J yazin\n");
            printf("Cevap girin:");
            scanf("%s", answer);

            if (strcmp(dogru, answer) == 0)
            {
                printf("\nCevap doğru\n");
                *b = *b + 1;
            }
            else if (strcmp("0", answer) == 0)
            {
                *a = 2;//ÇEKİLMEK İCİN
            }
            else if (strcmp("J", answer) == 0 && *jokerHak > 0)
            {
                char jokerAnswer[50];
                *jokerHak -= 1;
                printf("Joker kullanildi.Ilk cevabi girin:");
                scanf("%s", jokerAnswer);
                if (strcmp(dogru, jokerAnswer) == 0)
                {
                    printf("\nCevap doğru\n");
                    *b = *b + 1;
                }
                else
                {
                    printf("Ilk cevabiniz yanlişti.Ikinci cevabinizi giriniz: ");
                    scanf("%s", jokerAnswer);
                    if (strcmp(dogru, jokerAnswer) == 0)
                    {
                        printf("\nCevap doğru\n");
                        *b = *b + 1;
                    }
                    else
                    {
                        printf("\nYanliş cevap\n");
                        *a = 1;//YANLIŞ CEVAP VERİLDİĞİNDE
                    }
                }
            }
            else
            {
                printf("\nYanliş cevap\n");
                *a = 1;
            }
            return;
        }
        lineCounter++;
    }
    // Eğer hiç uygun soru bulunamazsa, yeni bir rastgele sayı seç
    num = randNumber();
    randQuestion(fptr, num, a, b, jokerHak);
}

void questionValue(int *b)//angi soru seviyesinde olunduğuna bağlı olarak, soru değerini ekrana yazdırır.
{
    int deger;
    switch (*b)
    {
    case 1:
        deger = 2000;
        break;
    case 2:
        deger = 5000;
        break;
    case 3:
        deger = 7500;
        break;
    case 4:
        deger = 10000;
        break;
    case 5:
        deger = 20000;
        break;
    case 6:
        deger = 30000;
        break;
    case 7:
        deger = 50000;
        break;
    case 8:
        deger = 100000;
        break;
    case 9:
        deger = 200000;
        break;
    case 10:
        deger = 300000;
        break;
    case 11:
        deger = 500000;
        break;
    case 12:
        deger = 1000000;
        break;
    default:
        deger = 0;
        break;
    }
    printf("----%d----- değerindeki soru \n", deger);
}

void moneyCollect(int *a, int *b, int *kasa, char *name, char *lastName)//Oyuncunun kazandığı parayı hesaplar ve kazananlar dosyasına yazar.
{
    switch (*b)
    {
    case 1:
        *kasa = 0;
        break;
    case 2:
        *kasa = (*a == 1) ? 0 : 2000;
        break;
    case 3:
        *kasa = 5000;
        break;
    case 4:
        *kasa = (*a == 1) ? 5000 : 7500;
        break;
    case 5:
        *kasa = (*a == 1) ? 5000 : 10000;
        break;
    case 6:
        *kasa = (*a == 1) ? 5000 : 20000;
        break;
    case 7:
        *kasa = (*a == 1) ? 5000 : 30000;
        break;
    case 8:
        *kasa = 50000;
        break;
    case 9:
        *kasa = (*a == 1) ? 50000 : 100000;
        break;
    case 10:
        *kasa = (*a == 1) ? 50000 : 200000;
        break;
    case 11:
        *kasa = (*a == 1) ? 50000 : 300000;
        break;
    case 12:
        *kasa = (*a == 1) ? 50000 : 500000;
        break;
    case 13:
        *kasa = (*a == 0) ? 1000000 : *kasa;
        break;
    default:
        *kasa = 0;
        break;
    }
    printf("%d tl para kazandiniz\n", *kasa);

    FILE *file = fopen("kazananlar.txt", "a");
    if (file == NULL)
    {
        printf("Kazananlar dosyasi acilamadi.\n");
        return;
    }

    fprintf(file, "Ad: %s, Soyad: %s, Kazanilan Para: %d tl\n", name, lastName, *kasa);
    fclose(file);
}
