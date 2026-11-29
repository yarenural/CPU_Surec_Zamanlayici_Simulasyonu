/*
 * GOREV DAGILIMI:
 *   Elif : ortak fonksiyonlar + FCFS + Round Robin
 *   Yaren: SJF + hesaplamalar + yazdirma
 *   main ve karsilastir: birlikte
 *
 * GLOBAL DEGISKENLER (sadece bunlar, Gantt semasi ve saat icin ortak):
 *   gSurec[], gBas[], gBit[] : Gantt bloklari (paralel diziler)
 *   gBlok   : Gantt blok sayisi
 *   gSaat   : simulasyon saati
 *   gBaglam : baglam degisimi sayisi
 *   gSon    : Gantt'a eklenen son surecin numarasi (-1 = henuz yok)
 */
 
#include <stdio.h>

#define MAX 10     /* en fazla surec sayisi */
#define BOS -1     /* Gantt'ta bosta blogu isareti */

int gSurec[200];
int gBas[200];
int gBit[200];
int gBlok = 0;
int gSaat = 0;
int gBaglam = 0;
int gSon = -1;

/* ================= ELIF : ORTAK FONKSIYONLAR ================= */

/* Yazan: Elif
 * Her algoritmadan once sistemi sifirlar: global degiskenleri sifirlar,
 * kalan[] dizisini cpu[] ile doldurur, bitis[] dizisini 0 yapar.
 * Diziler adresle gectigi icin main'deki kalan[] ve bitis[] degisir. */
int sifirla(int n, int cpu[], int kalan[], int bitis[]) {
    int i;
    gBlok = 0;
    gSaat = 0;
    gBaglam = 0;
    gSon = -1;
    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
        bitis[i] = 0;
    }
    return 0;
}

/* Yazan: Elif
 * Gantt'a bir blok ekler. Onceki surec blogundan farkli bir surec gelirse
 * baglam degisimi 1 artar. Ilk surec ve bosta bloklari sayilmaz. */
int blokEkle(int surec, int bas, int bit) {
    if (surec != BOS) {
        if (gSon != -1 && gSon != surec) {
            gBaglam++;
        }
        gSon = surec;
    }
    gSurec[gBlok] = surec;
    gBas[gBlok] = bas;
    gBit[gBlok] = bit;
    gBlok++;
    return 0;
}

/* Yazan: Elif
 * Bitmemis (kalan > 0) en az bir surec varsa 1, yoksa 0 dondurur. */
int bitmemisVar(int n, int kalan[]) {
    int i;
    for (i = 0; i < n; i++) {
        if (kalan[i] > 0) {
            return 1;
        }
    }
    return 0;
}

/* Yazan: Elif
 * Bitmemis sureclerin en erken gelis zamanini dondurur (bosta kurali icin). */
int enErkenGelis(int n, int gelis[], int kalan[]) {
    int i, en = -1;
    for (i = 0; i < n; i++) {
        if (kalan[i] > 0 && (en == -1 || gelis[i] < en)) {
            en = gelis[i];
        }
    }
    return en;
}

/* ================= ELIF : FCFS ================= */

/* Yazan: Elif
 * FCFS: her adimda gelis zamani en kucuk (esitse numarasi kucuk) bitmemis
 * sureci secer ve sonuna kadar calistirir. Gerekirse once bosta blogu ekler. */
int fcfs(int n, int gelis[], int kalan[], int bitis[]) {
    int adim, i, sec;
    for (adim = 0; adim < n; adim++) {
        sec = -1;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && (sec == -1 || gelis[i] < gelis[sec])) {
                sec = i;
            }
        }
        if (gelis[sec] > gSaat) {
            blokEkle(BOS, gSaat, gelis[sec]);
            gSaat = gelis[sec];
        }
        blokEkle(sec, gSaat, gSaat + kalan[sec]);
        gSaat = gSaat + kalan[sec];
        kalan[sec] = 0;
        bitis[sec] = gSaat;
    }
    return 0;
}

/* ================= ELIF : ROUND ROBIN ================= */

/* Yazan: Elif
 * Round Robin: P1'den Pn'ye dolasir. Gelmis ve bitmemis surec en fazla
 * 'zaman' kadar calisir. Bir turda kimse calismadiysa saat en erken gelise
 * ilerler (bosta blogu). 'zaman' degerle (by-value) aktarilir. */
int roundRobin(int n, int zaman, int gelis[], int kalan[], int bitis[]) {
    int i, sure, calisti, t;
    while (bitmemisVar(n, kalan)) {
        calisti = 0;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= gSaat) {
                sure = kalan[i];
                if (sure > zaman) {
                    sure = zaman;
                }
                blokEkle(i, gSaat, gSaat + sure);
                gSaat = gSaat + sure;
                kalan[i] = kalan[i] - sure;
                if (kalan[i] == 0) {
                    bitis[i] = gSaat;
                }
                calisti = 1;
            }
        }
        if (calisti == 0) {
            t = enErkenGelis(n, gelis, kalan);
            blokEkle(BOS, gSaat, t);
            gSaat = t;
        }
    }
    return 0;
}

/* ================= YAREN : SJF ================= */

/* Yazan: Yaren
 * SJF (kesintisiz): CPU bosaldiginda gelmis surecler arasindan CPU suresi en
 * kisa olani secer. Esitlikte gelis zamani erken olan, o da esitse numarasi
 * kucuk olan secilir. Gelmis surec yoksa bosta blogu eklenir. */
int sjf(int n, int gelis[], int cpu[], int kalan[], int bitis[]) {
    int i, sec, t;
    while (bitmemisVar(n, kalan)) {
        sec = -1;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= gSaat) {
                if (sec == -1 || cpu[i] < cpu[sec] ||
                    (cpu[i] == cpu[sec] && gelis[i] < gelis[sec])) {
                    sec = i;
                }
            }
        }
        if (sec == -1) {
            t = enErkenGelis(n, gelis, kalan);
            blokEkle(BOS, gSaat, t);
            gSaat = t;
        } else {
            blokEkle(sec, gSaat, gSaat + kalan[sec]);
            gSaat = gSaat + kalan[sec];
            kalan[sec] = 0;
            bitis[sec] = gSaat;
        }
    }
    return 0;
}

/* ================= YAREN : HESAPLAMA ================= */

/* Yazan: Yaren
 * Paralel dizilerle donus ve bekleme surelerini hesaplar. Ayni indeks ayni
 * sureci gosterir (veri tutarliligi). donus = bitis - gelis,
 * bekleme = donus - cpu. donus[] ve bekleme[] cagiran tarafta dolmus olur. */
int sureleriHesapla(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[]) {
    int i;
    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
    return 0;
}

/* Yazan: Yaren
 * Ortalama bekleme ve ortalama donus suresini hesaplar. Iki sonuc gerektigi
 * icin return yerine pointer parametreler (*ortBek, *ortDon) kullanilir:
 * return tek deger dondurur, pointer ise cagiranin degiskenlerini yazar. */
int ortalamalar(int n, int donus[], int bekleme[], double *ortBek, double *ortDon) {
    int i, topBek = 0, topDon = 0;
    for (i = 0; i < n; i++) {
        topBek = topBek + bekleme[i];
        topDon = topDon + donus[i];
    }
    *ortBek = (double)topBek / n;
    *ortDon = (double)topDon / n;
    return 0;
}

/* ================= YAREN : YAZDIRMA ================= */

/* Yazan: Yaren
 * static lokal degisken ornegi: sayac fonksiyon bitince silinmez (omru
 * programin sonuna kadar), ama yalnizca bu fonksiyonun icinden erisilir
 * (kapsami fonksiyon). Boylece 1., 2., 3. algoritma numarasi verilir. */
int baslikYaz(char ad[]) {
    static int sayac = 0;
    sayac++;
    printf("\n===== %d. Algoritma: %s =====\n", sayac, ad);
    return 0;
}

/* Yazan: Yaren
 * Gantt semasini yazar: [P1 0-5], bosta icin [BOS 9-20]. Satirda en fazla 6 blok. */
int ganttYaz() {
    int i;
    printf("Gantt:\n");
    for (i = 0; i < gBlok; i++) {
        if (gSurec[i] == BOS) {
            printf("[BOS %d-%d] ", gBas[i], gBit[i]);
        } else {
            printf("[P%d %d-%d] ", gSurec[i] + 1, gBas[i], gBit[i]);
        }
        if ((i + 1) % 6 == 0 || i == gBlok - 1) {
            printf("\n");
        }
    }
    return 0;
}

/* Yazan: Yaren
 * Sonuc tablosunu surec numarasi sirasiyla yazar. */
int tabloYaz(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[]) {
    int i;
    printf("\nSurec Gelis CPU Bitis Donus Bekleme\n");
    for (i = 0; i < n; i++) {
        printf("P%-4d %-5d %-3d %-5d %-5d %-7d\n", i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }
    return 0;
}

/* Yazan: Yaren
 * Ozeti yazar: ortalamalar (2 basamak) ve baglam degisimi sayisi. */
int ozetYaz(double ortBek, double ortDon) {
    printf("\nOrtalama bekleme: %.2f\n", ortBek);
    printf("Ortalama donus  : %.2f\n", ortDon);
    printf("Baglam degisimi : %d\n", gBaglam);
    return 0;
}

/* ================= KARSILASTIRMA (birlikte) ================= */

/* Yazan: Elif ve Yaren
 * Uc algoritmanin ortalama bekleme surelerini yan yana yazar ve en dusugu
 * belirtir. Esitlikte FCFS, SJF, Round Robin sirasiyla ilk olan secilir. */
int karsilastir(double fcfsBek, double sjfBek, double rrBek) {
    printf("\n===== KARSILASTIRMA (ortalama bekleme) =====\n");
    printf("FCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n", fcfsBek, sjfBek, rrBek);
    if (fcfsBek <= sjfBek && fcfsBek <= rrBek) {
        printf("En dusuk: FCFS\n");
    } else if (sjfBek <= rrBek) {
        printf("En dusuk: SJF\n");
    } else {
        printf("En dusuk: Round Robin\n");
    }
    return 0;
}

/* ================= MAIN (birlikte) ================= */

/* Yazan: Elif ve Yaren
 * Surecleri bir kez okur, ayni veriyle uc algoritmayi calistirir, sonuclari
 * yazar ve karsilastirir. */
int main() {
    int n, zaman, i;
    int gelis[MAX], cpu[MAX];        /* paralel diziler: ayni indeks = ayni surec */
    int kalan[MAX], bitis[MAX];
    int donus[MAX], bekleme[MAX];
    double fcfsBek, fcfsDon, sjfBek, sjfDon, rrBek, rrDon;

    printf("Surec sayisi (1-%d): ", MAX);
    scanf("%d", &n);
    while (n < 1 || n > MAX) {
        printf("Gecersiz, tekrar girin: ");
        scanf("%d", &n);
    }
    for (i = 0; i < n; i++) {
        printf("P%d gelis zamani: ", i + 1);
        scanf("%d", &gelis[i]);
        printf("P%d CPU suresi: ", i + 1);
        scanf("%d", &cpu[i]);
    }
    printf("Zaman dilimi (quantum): ");
    scanf("%d", &zaman);

    /* 1) FCFS */
    sifirla(n, cpu, kalan, bitis);
    baslikYaz("FCFS");
    fcfs(n, gelis, kalan, bitis);
    sureleriHesapla(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, donus, bekleme, &fcfsBek, &fcfsDon);
    ganttYaz();
    tabloYaz(n, gelis, cpu, bitis, donus, bekleme);
    ozetYaz(fcfsBek, fcfsDon);

    /* 2) SJF */
    sifirla(n, cpu, kalan, bitis);
    baslikYaz("SJF");
    sjf(n, gelis, cpu, kalan, bitis);
    sureleriHesapla(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, donus, bekleme, &sjfBek, &sjfDon);
    ganttYaz();
    tabloYaz(n, gelis, cpu, bitis, donus, bekleme);
    ozetYaz(sjfBek, sjfDon);

    /* 3) Round Robin */
    sifirla(n, cpu, kalan, bitis);
    baslikYaz("Round Robin");
    roundRobin(n, zaman, gelis, kalan, bitis);
    sureleriHesapla(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, donus, bekleme, &rrBek, &rrDon);
    ganttYaz();
    tabloYaz(n, gelis, cpu, bitis, donus, bekleme);
    ozetYaz(rrBek, rrDon);

    karsilastir(fcfsBek, sjfBek, rrBek);
    return 0;
}
