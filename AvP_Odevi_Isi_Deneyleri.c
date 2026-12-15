#include <stdio.h>
#include <stdlib.h>



const char *malzemeler[8] = {                                    //burada bi takim diziler tanimladim sizin verdiginiz bilgilere dayanarak deneyde kullanmak icin
    "Aluminyum",
    "Bakir",
    "Demir",
    "Gumus",
    "Altin",
    "Kursun",
    "Titanyum",
    "Cam"
};


const double ozgulisi[8] = {
    900, 385, 450, 235, 129, 128, 523, 840
};


const double genlesmekatsayisi[8] = {
    0.000023, 0.000017, 0.000012, 0.000019,
    0.000014, 0.000029, 0.0000086, 0.000009
};


const double ozkutle[8] = {
    2700, 8960, 7870, 10490,
    19300, 11340, 4510, 2500
};


const double isiiletkenligi[8] = {
    237, 401, 80, 429, 318, 35, 22, 1.0
};

const double csu = 4186;

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);        //ismindende anlasilacagi uzere projede istediginiz en buyuk ve en kucukleri degerleri olusturmak icin bu fonksiyonu kurdum

void deney2(const double *ozgulisi, double *Q, double *m)                                //normalde deney 1 ile baslamasi gerekiyordu (aslinda cok bi farki yokta goze hitap etmek amaciyla 1 le baslabilirdi lakin ilk defa C dilinde bu kadar buyuk bir proje yaptigim icin bi hata oldu duzeltmeye calisirkende yani deney1 ile 2 nin yerini de�i�tirirken bi s�k�nt� ��k�ca��ndan korktu�um i�in b�yle b�rakt�m
{
    double delta_t;                                                                      //
    double *sonuclar;

    sonuclar = malloc(8 * sizeof(double));                                               //8 tane double icin bellekteki yeri ayarladik diger yerlerdede yani diger deneylerdede bulunuyor genelde bu satirlar

    if (sonuclar == NULL)                                                                // Eger malloc bellek ayiramazsa NULL dondurur, biz de bunu kontrol edip hata mesaji veriyoruz.
    {
        printf("Bellek ayirma hatasi!\n");
        return;
    }




    while (1)                                                                            //while kullanmak istedim cunku daha rahat ve buna uyuyor bunu deneylerin hepside giriceksiniz genelde 2 3 veya 4 tane olucak her deney fonksiyonunda
    {
        printf("Kutle degerini giriniz (kg): ");

        if (scanf("%lf", m) != 1)                                                        //sayilar yerine bir deger girilince hata vermesini sagliyor yine diger satirlardada gorulecek bir satir
        {
            printf("Gecersiz giris!\n");
            while (getchar() != '\n');                                                   //hatali bi girisi temizlerler yine diger satirlarda fazlasiyla gorecez
            continue;
        }

        *m = (*m < 0) ? -*m : *m;                                                        //deger eksi yani negatifse onu pozitif varsaymak icin yapilan bir dokunus buda ilerleyen yerlede gorulur

        if (*m != 0)                                                                     //yine m sifir olmamasi icin yapilan bir satir yine ilerleyen kodlardada gorulecek kendisi
        {
            break;
        }
        printf("Kutle sifir olamaz! Tekrar deneyiniz.\n");
    }




    while (1)
    {
        printf("Isi miktarini giriniz (J): ");

        if (scanf("%lf", Q) == 1)                                                        //girilen degerin sayi olup olmadigini kontlor ediyor ileriki kodlardada gorecez
        {
            break;
        }

        printf("Gecersiz giris! Tekrar deneyiniz.\n");
        while (getchar() != '\n');                                                       //karsimiza cikicak demistim yine ayni gorevde satir
    }

    for (int i = 0; i < 8; i++)                                                          //klasik bi for dongusu bunu amaci en yukaridaki verilen malzemeler  ve verilen bilgiler uzerinden sirayla islem yapmak yine ileriki zamanlardada bol bol gorecegimiz bir kod
    {
        delta_t = *Q / (*m * *(ozgulisi + i));                                           //deneyde verilen islem  satiri
        *(sonuclar + i) = delta_t;
    }

    int maxIndis, minIndis;                                                              //asagidaki for dongusu dahil olamk uzere tum kodlarin amaci en buyuk degeri ve en kucuk degeri gostermek yine her deney fonksiyonunda var kod

    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    for (int i = 0; i < 8; i++)
    {
        printf("%s: %.2f C\n",
               *(malzemeler + i), *(sonuclar + i));
    }

    printf("\nEn buyuk sicaklik degisimi: %s (%.2f C)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis));

    printf("En kucuk sicaklik degisimi: %s (%.2f C)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis));

    free(sonuclar);                                                                       //bellegi serbest birakmak icin kullaniliyor yine diger satirlarda ve deneylerdede gorulecek
}







void deney1(const double *ozgulisi, const double *m, const double *delta_t)  //deney 1 yine hemen hemen deney 2 deki yazdigim yorum satirlari bunun içinde gecerli
{
    double Q;
    int maxIndis, minIndis;

    double *sonuclar = malloc(8 * sizeof(double));

    if (sonuclar == NULL)
    {
        printf("Bellek ayirma hatasi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
    {
        Q = (*m) * *(ozgulisi + i) * (*delta_t);
        if (*delta_t < 0)
    {
        printf("%s: Cisim isi verdi.\n", *(malzemeler + i));
    }
        *(sonuclar + i) = Q;
    }

    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    for (int i = 0; i < 8; i++)
    {
        printf("%s: %.2f J\n",
               *(malzemeler + i), *(sonuclar + i));
    }

    printf("\nEn buyuk isi miktari: %s (%.2f J)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis));

    printf("En kucuk isi miktari: %s (%.2f J)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis));

    free(sonuclar);
}


void deney3(const double *ozkutle, double *hacim) // deney 3 yine hemen hemen ayni mantik cok bi farklilik yok o yuzden yorum satiri eklemeyecegim ekstra
{
    int maxIndis, minIndis;
while (1)
{
    printf("Hacmi giriniz (m^3): ");

    if (scanf("%lf", hacim) == 1)
    {
        break;
    }

    printf("Gecersiz giris!\n");
    while (getchar() != '\n');
}

*hacim = (*hacim < 0) ? -(*hacim) : *hacim;
double *sonuclar = malloc(8 * sizeof(double));

if (sonuclar == NULL)
{
    printf("Bellek ayirma hatasi!\n");
    return;
}

for (int i = 0; i < 8; i++)
{
    *(sonuclar + i) = *(ozkutle + i) * (*hacim);
}
enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);
for (int i = 0; i < 8; i++)
{
    printf("%s: %.2f kg\n", *(malzemeler + i), *(sonuclar + i));
}
    printf("En buyuk kutle: %s (%.2f kg)\n",
            *(malzemeler + maxIndis), *(sonuclar + maxIndis));

    printf("En kucuk kutle: %s (%.2f kg)\n",
            *(malzemeler + minIndis), *(sonuclar + minIndis));
free(sonuclar);
}





void deney4(const char **malzemeler, const double *ozkutle, const double *ozgulisi, double *hacim)// deney 4 de de aman aman bi farklilik yok
{
    int maxIndis, minIndis;
while (1)
{
     printf("Hacmi giriniz (m^3): ");

    if (scanf("%lf", hacim) == 1)
    {
        break;
    }

    printf("Gecersiz giris!\n");
    while (getchar() != '\n');
}

*hacim = (*hacim < 0) ? -(*hacim) : *hacim;
double *sonuclar = malloc(8 * sizeof(double));

if (sonuclar == NULL)
{
    printf("Bellek ayirma hatasi!\n");
    return;
}
for (int i = 0; i < 8; i++)
{
    *(sonuclar + i) = *(ozkutle + i) * (*hacim) * *(ozgulisi + i);
}
enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

for (int i = 0; i < 8; i++)
{
    printf("%s: %.2f J/K\n",
           *(malzemeler + i), *(sonuclar + i));
}

printf("\nEn buyuk isi sigasi: %s (%.2f J/K)\n",
       *(malzemeler + maxIndis), *(sonuclar + maxIndis));

printf("En kucuk isi sigasi: %s (%.2f J/K)\n",
       *(malzemeler + minIndis), *(sonuclar + minIndis));

free(sonuclar);
}




void deney5(const char **malzemeler, const double *genlesmekatsayisi, double *L0, double *delta_t)// deney 5 de oyle
{
    int maxIndis, minIndis;
    double *sonuclar;

    while (1)
    {
        printf("ilk uzunlugu giriniz (m): ");

        if (scanf("%lf", L0) == 1)
        {
            break;
        }

        printf("Gecersiz giris!\n");
        while (getchar() != '\n');
    }

    *L0 = (*L0 < 0) ? -(*L0) : *L0;
    while (1)
    {
        printf("Sicaklik degisimini giriniz (C): ");

        if (scanf("%lf", delta_t) == 1)
        {
            break;
        }

        printf("Gecersiz giris!\n");
        while (getchar() != '\n');
    }

    sonuclar = malloc(8 * sizeof(double));

    if (sonuclar == NULL)
    {
        printf("Bellek ayirma hatasi!\n");
        return;
    }
    for (int i = 0; i < 8; i++)
    {
        *(sonuclar + i) = (*L0) * *(genlesmekatsayisi + i) * (*delta_t) * 1000;
    }
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);
    for (int i = 0; i < 8; i++)
    {
        printf("%s: %.2f mm\n",
               *(malzemeler + i), *(sonuclar + i));
    }
    printf("\nSon uzunluklar:\n");

    for (int i = 0; i < 8; i++)
    {
        printf("%s: %.6f m\n",
               *(malzemeler + i),
               (*L0) + (*(sonuclar + i) / 1000));
    }
    printf("\nEn buyuk uzama: %s (%.2f mm)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis));

    printf("En kucuk uzama: %s (%.2f mm)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis));

    free(sonuclar);
}


void deney6(const char **malzemeler, const double *genlesmekatsayisi, double *hacim, double *delta_t)//yine cok bi farklilik yok
{
    int maxIndis, minIndis;
    double *sonuclar;

    while (1)
    {
     printf("Hacmi giriniz (m^3): ");

    if (scanf("%lf", hacim) == 1)
    {
        break;
    }

    printf("Gecersiz giris!\n");
    while (getchar() != '\n');
}

*hacim = (*hacim < 0) ? -(*hacim) : *hacim;
 while (1)
{
    printf("Sicaklik degisimini giriniz (C): ");

    if (scanf("%lf", delta_t) == 1)
    {
        break;
    }

    printf("Gecersiz giris!\n");
    while (getchar() != '\n');
}
 sonuclar = malloc(8 * sizeof(double));

if (sonuclar == NULL)
{
    printf("Bellek ayirma hatasi!\n");
    return;
    }
    for (int i = 0; i < 8; i++)
    {
        *(sonuclar + i) = (*hacim) * 3 * *(genlesmekatsayisi + i) * (*delta_t) * 1000000;
    }
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);
    for (int i = 0; i < 8; i++)
    {
        printf("%s: %.2f cm^3\n",
               *(malzemeler + i), *(sonuclar + i));
    }

    printf("\nEn buyuk hacim genlesmesi: %s (%.2f cm^3)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis));

    printf("En kucuk hacim genlesmesi: %s (%.2f cm^3)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis));

    free(sonuclar);
}








void deney7(const char **malzemeler, const double *isiiletkenligi, double *alan, double *T1, double *T2, double *kalinlik)//bununda aslinda cok bi farki yok ama ben yinede bunuda anlatmak istedim belki girilen deger sayisi fazla oldugu icindir
{
    int maxIndis, minIndis;
    double *sonuclar;

    while (1)
    {
     printf("Kesit alanini giriniz (m^2): ");

    if (scanf("%lf", alan) == 1)                                                                                           //sayi olup olmadigini kontrol ediyor girilen degerin
    {
        break;
    }

    printf("Gecersiz giris!\n");                                                                                           //eger sayi harici birseyse bu yazi cikip tekrar deger ister
    while (getchar() != '\n');
}
    *alan = (*alan < 0) ? -(*alan) : *alan;                                                                                //klasik negatifi pozitif algilamak icin yapildi buda
    while (1)
    {
        printf("Kalinligi giriniz (m): ");

        if (scanf("%lf", kalinlik) == 1 && *kalinlik != 0)                                                                 //kalinlik 0 olamaz onunla alakali bir kod
        {
            break;
        }

        printf("Gecersiz giris! Kalinlik sifir olamaz.\n");
        while (getchar() != '\n');
}
    *kalinlik = (*kalinlik < 0) ? -(*kalinlik) : *kalinlik;
    while (1)
{
        printf("Birinci yuzeyin sicakligini giriniz (C): ");

        if (scanf("%lf", T1) == 1)                                                       //sayisal deger kontrol etmece
        {
            break;
        }

        printf("Gecersiz giris!\n");
        while (getchar() != '\n');
}
    while (1)
{
        printf("Ikinci yuzeyin sicakligini giriniz (C): ");

        if (scanf("%lf", T2) == 1)
    {
            break;
    }

        printf("Gecersiz giris!\n");
        while (getchar() != '\n');
}
        sonuclar = malloc(8 * sizeof(double));

        if (sonuclar == NULL)
{
        printf("Bellek ayirma hatasi!\n");
            return;
}
for (int i = 0; i < 8; i++)
{
    *(sonuclar + i) = *(isiiletkenligi + i) * (*alan) * (*T1 - *T2) / (*kalinlik);   // deney islemi
}
enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);                                     //en buyuk en kucuk meselesi

for (int i = 0; i < 8; i++)
{
    printf("%s: %.2f W\n",
           *(malzemeler + i), *(sonuclar + i));
}
    printf("\nEn buyuk isi iletim gucu: %s (%.2f W)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis));

printf("En kucuk isi iletim gucu: %s (%.2f W)\n",
       *(malzemeler + minIndis), *(sonuclar + minIndis));

    free(sonuclar);
}





void deney8(const char **malzemeler, const double *ozgulisi, double *m, double *delta_t, double *P) // yine buda digerlerinden pek bi ozelligi yok ya tabiki kullanilan formuller istenen degerler hesaplanan sayilar vb. degisiyor ama temelde hepsi ayni mantik
{



    int maxIndis, minIndis;
    double *sonuclar;

while (1)
{
    printf("Kutleyi giriniz (kg): ");

    if (scanf("%lf", m) == 1)
    {
        break;
    }

    printf("Gecersiz giris!\n");
    while (getchar() != '\n');
}
*m = (*m < 0) ? -(*m) : *m;

while (1)
{
    printf("Sicaklik degisimini giriniz (C): ");

    if (scanf("%lf", delta_t) == 1 && *delta_t >= 0)
    {
        break;
    }

    printf("Gecersiz giris! Sicaklik degisimi negatif olamaz.\n");
    while (getchar() != '\n');
}




while (1)
{
    printf("Isiticinin gucunu giriniz (W): ");

    if (scanf("%lf", P) == 1 && *P != 0)
    {
        break;
    }

    printf("Gecersiz giris! Isitici gucu sifir olamaz.\n");
    while (getchar() != '\n');
}

*P = (*P < 0) ? -(*P) : *P;









        sonuclar = malloc(8 * sizeof(double));

        if (sonuclar == NULL)
{
        printf("Bellek ayirma hatasi!\n");
            return;
}
for (int i = 0; i < 8; i++)
{
    *(sonuclar + i) = (*m) * *(ozgulisi + i) * (*delta_t) / (*P);
}
enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

for (int i = 0; i < 8; i++)
{
    printf("%s: %.2f saniye\n",
           *(malzemeler + i), *(sonuclar + i));
    printf("  (%d dakika %d saniye)\n",
            (int)(*(sonuclar + i) + 0.5) / 60,
            (int)(*(sonuclar + i) + 0.5) % 60);
}
    printf("\nEn uzun isitma suresi: %s (%.2f saniye)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("  (%d dakika %d saniye)\n",
       (int)(*(sonuclar + maxIndis) + 0.5) / 60,
       (int)(*(sonuclar + maxIndis) + 0.5) % 60);

    printf("En kisa isitma suresi: %s (%.2f saniye)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("  (%d dakika %d saniye)\n",
       (int)(*(sonuclar + minIndis) + 0.5) / 60,
       (int)(*(sonuclar + minIndis) + 0.5) % 60);

    free(sonuclar);




}






int deney9(const char **malzemeler, const double *ozgulisi, const double *csu, double *m1, double *T1, double *m2, double *T2)// bunun biraz ozel yanlari var o yuzden bazi yerlerini aciklayacagim
{
     int maxIndis, minIndis;
     double *sonuclar;

while (1)
{
    printf("1. kutleyi giriniz (kg): ");

    if (scanf("%lf", m1) == 1)
    {
        break;
    }

    printf("Gecersiz giris!\n");
    while (getchar() != '\n');
}
*m1 = (*m1 < 0) ? -(*m1) : *m1;

    while (1)
    {
    printf("1. malzemenin ilk sicakligini giriniz (C): ");

            if (scanf("%lf", T1) == 1)
        {
            break;
        }

        printf("Gecersiz giris! Tekrar deneyiniz.\n");
        while (getchar() != '\n');
    }

while (1)
{
    printf("suyun kutlesini giriniz (kg): ");

    if (scanf("%lf", m2) == 1)
    {
        break;
    }

    printf("Gecersiz giris!\n");
    while (getchar() != '\n');
}
*m2 = (*m2 < 0) ? -(*m2) : *m2;

while (*m1 == 0 && *m2 == 0)
{
    printf("Iki kutle de sifir olamaz! Tekrar giriniz.\n");

    while (1)
    {
        printf("1. kutleyi giriniz (kg): ");
        if (scanf("%lf", m1) == 1)
            break;

        printf("Gecersiz giris!\n");
        while (getchar() != '\n');
    }
    *m1 = (*m1 < 0) ? -(*m1) : *m1;

    while (1)
    {
        printf("Suyun kutlesini giriniz (kg): ");
        if (scanf("%lf", m2) == 1)
            break;

        printf("Gecersiz giris!\n");
        while (getchar() != '\n');
    }
    *m2 = (*m2 < 0) ? -(*m2) : *m2;
}

    while (1)
    {
    printf("suyun ilk sicakligini giriniz (C): ");

            if (scanf("%lf", T2) == 1)
        {
            break;
        }

        printf("Gecersiz giris! Tekrar deneyiniz.\n");
        while (getchar() != '\n');
    }
    if (*T1 > *T2)                                                                 //bunu yanlıs hatirlamiyorsa ozellikle istediniz kisaca ilk sicaklik son sicakliktan buyukse malzeme isi verir su alir tam tersi durumdada tam tersi olur son secenekte esit olmalari o da olursa isi alisverisi olmaz
{
        printf("Malzeme isi verdi, su isi aldi.\n");
}
    else if (*T1 < *T2)
{
        printf("Malzeme isi aldi, su isi verdi.\n");
}
    else
{
        printf("Isi alisverisi olmadi.\n");
}
    sonuclar = malloc(8 * sizeof(double));

    if (sonuclar == NULL)
{
    printf("Bellek ayirma hatasi!\n");
    return 0;
}
    for (int i = 0; i < 8; i++)
{
    *(sonuclar + i) =
        ((*m1) * *(ozgulisi + i) * (*T1) + (*m2) * (*csu) * (*T2)) /
        ((*m1) * *(ozgulisi + i) + (*m2) * (*csu));
}
enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

printf("\n--- DENGE SICAKLIKLARI ---\n");   // deney sicakliklarini aciklamak icin yine

for (int i = 0; i < 8; i++)
{
    printf("%s: %.2f C\n", *(malzemeler + i), *(sonuclar + i));
}

printf("\nEn yuksek denge sicakligi: %s (%.2f C)\n",
       *(malzemeler + maxIndis), *(sonuclar + maxIndis));

printf("En dusuk denge sicakligi: %s (%.2f C)\n",
       *(malzemeler + minIndis), *(sonuclar + minIndis));
free(sonuclar);
return 1;
}













void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)   //tum deneylerdeki en buyuk kucuk meselesi bu fonksiyon sayesinde oluyor
{
    *maxIndis = 0;
    *minIndis = 0;

    for (int i = 1; i < n; i++)
    {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
        {
            *maxIndis = i;
        }

        if (*(sonuclar + i) < *(sonuclar + *minIndis))
        {
            *minIndis = i;
        }
    }
}





int main()                                              // main kismi
{
    char muhendisAdi[100];                              // deger tanimlamaca
    char sicilNo[30];
    double m;
    double delta_t;
    double Q;
    double hacim;
    double L0;
    double alan;
    double T1;
    double T2;
    double kalinlik;
    double P;
    double m1;
    double m2;
    int secim;
    int deneysayisi = 0;
    printf("Muhendisin adini giriniz: ");                       //isim girme
fgets(muhendisAdi, sizeof(muhendisAdi), stdin);

printf("Laboratuvar sicil numarasini giriniz: ");               //sicil no girme yeri
fgets(sicilNo, sizeof(sicilNo), stdin);

    while (1)
{
        printf("\n========== DENEY TUTANAGI ==========\n");                     //ilk karsilasacagimiz ekranin olusturulmasi
        printf("Muhendis : %s", muhendisAdi);
        printf("Sicil No : %s", sicilNo);
        printf("===================================\n");

        printf("\n1 - Isi miktari deneyi\n");
        printf("2 - Sicaklik degisimi deneyi\n");
        printf("3 - Kutle deneyi\n");
        printf("4 - Isi sigasi deneyi\n");
        printf("5 - Boyca uzama deneyi\n");
        printf("6 - Hacimce genlesme deneyi\n");
        printf("7 - Isi iletimi deneyi\n");
        printf("8 - Isitma suresi deneyi\n");
        printf("9 - Kalorimetre deneyi\n");
        printf("0 - Cikis\n");



    while (1)                                                              //bura kisaca bizden sayisal bir deger ve b sayila degerin 0-9 arasinda (0 ve 9 dahil) olmasini istiyor
    {
        printf("Seciminiz: ");

        if (scanf("%d", &secim) != 1)
        {
            printf("Gecersiz giris!\n");
            while (getchar() != '\n');
            continue;
        }

        if (secim >= 0 && secim <= 9)
        {
            break;
        }

        printf("0,1,2,3,4,5,6,7,8 veya 9 giriniz!\n");
    }

if (secim == 0)
{
    break;
}

if (secim == 1)                                                              // deney 1 de digerlerinden farkli olarak degerleri kendi fonksiyonunun icinde degil burada yani main kisminda aliyor sonra deney1 fonksiyonuna gonderiyoruz bu bi istisna daha kolay olmasi icin yapildi digerlerinde yok zaten fark edilmistir
{
        while (1)
        {
            printf("Kutle degerini giriniz (kg): ");

            if (scanf("%lf", &m) == 1)
                break;

            printf("Gecersiz giris!\n");
            while (getchar() != '\n');
        }

        m = (m < 0) ? -m : m;

        while (1)
        {
            printf("Sicaklik degisimini giriniz (C): ");

            if (scanf("%lf", &delta_t) == 1)
                break;

            printf("Gecersiz giris!\n");
            while (getchar() != '\n');
        }

        deney1(ozgulisi, &m, &delta_t);           //kisaca fonksiyona gonderen bir kod asagidaki secimlerin hepsinde var
        deneysayisi++;                            //deney sayisini artirmak icin bir kod yine asagidaki secimlerin hepsinde var
    }
    else if (secim == 2)
    {
        deney2(ozgulisi, &Q, &m);
        deneysayisi++;
    }
    else if (secim == 3)
    {
        deney3(ozkutle, &hacim);
        deneysayisi++;
    }
    else if (secim == 4)
    {
        deney4(malzemeler, ozkutle, ozgulisi, &hacim);
        deneysayisi++;
    }
    else if (secim == 5)
    {
        deney5(malzemeler, genlesmekatsayisi, &L0, &delta_t);
        deneysayisi++;
    }
    else if (secim == 6)
    {
        deney6(malzemeler, genlesmekatsayisi, &hacim, &delta_t);
        deneysayisi++;
    }
    else if (secim == 7)
    {
        deney7(malzemeler, isiiletkenligi, &alan, &T1, &T2, &kalinlik);
        deneysayisi++;
    }

    else if (secim == 8)
{
        deney8(malzemeler, ozgulisi, &m, &delta_t, &P);
        deneysayisi++;
}
else if (secim == 9)
{
    if (deney9(malzemeler, ozgulisi, &csu, &m1, &T1, &m2, &T2) == 1)
    {
        deneysayisi++;
    }
}



}
    printf("\nToplam yapilan deney sayisi: %d\n", deneysayisi);      // deney sayisini yazdiriyor
    return 0;
}


















































































































































































































































































