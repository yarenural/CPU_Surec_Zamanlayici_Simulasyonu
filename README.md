# CPU Süreç Zamanlayıcı Simülasyonu

Algoritma ve Programlama dersi grup ödevi kapsamında, tek çekirdekli bir işlemcinin süreç zamanlama (CPU Scheduling) algoritmalarını **C dilinde** simüle eden programdır.

Program gerçek süreçler çalıştırmaz; sanal bir saat sayacı (`gSaat`) ilerleterek süreçleri sırayla **FCFS**, **SJF (kesintisiz)** ve **Round Robin (tur tabanlı)** algoritmalarıyla çalıştırır, Gantt şeması çizer, süre metriklerini hesaplar ve algoritmaları ortalama bekleme süresine göre karşılaştırır.

## 👥 Grup Üyeleri ve Görev Dağılımı

| Üye | Sorumluluklar |
| :--- | :--- |
| **Elif** | Ortak yardımcı fonksiyonlar (`sifirla`, `blokEkle`, `bitmemisVar`, `enErkenGelis`), **FCFS** ve **Round Robin** algoritmaları |
| **Yaren** | **SJF** algoritması, süre/ortalama hesaplamaları (`sureleriHesapla`, `ortalamalar`), yazdırma fonksiyonları (`baslikYaz`, `ganttYaz`, `tabloYaz`, `ozetYaz`) |
| **Birlikte** | `main()` ve `karsilastir()` fonksiyonları |

## ⚙️ Kısıtlamalar ve Teknik Tasarım

- **İzin verilen kütüphane:** Yalnızca `<stdio.h>`
- **Kullanılmayanlar:** `struct`, `malloc/free` ve yalnızca belirtilenler dışındaki global değişkenler
- **Global Değişkenler:** Yalnızca Gantt şeması ve simülasyon saati için ortak kullanılan `gSurec[]`, `gBas[]`, `gBit[]`, `gBlok`, `gSaat`, `gBaglam`, `gSon`
- **Sabitler:** `MAX = 10` (en fazla süreç sayısı), `BOS = -1` (Gantt şemasında boşta bloğu işareti)
- **Temel C Prensipleri:**
  - **Paralel Diziler:** `gelis[]`, `cpu[]`, `kalan[]`, `bitis[]`, `donus[]`, `bekleme[]` dizilerinde aynı indeks aynı süreci temsil eder.
  - **Pointer Parametreler:** `ortalamalar()` fonksiyonu iki sonuç (`*ortBek`, `*ortDon`) döndürmek için pointer parametre kullanır.
  - **`static` Lokal Değişken:** `baslikYaz()` içindeki `sayac` değişkeni yalnızca bu fonksiyonun içinden erişilir ancak program bitene kadar değerini korur (`1.`, `2.`, `3.`).
  - **Değerle vs Adresle Aktarım:** `zaman` (quantum) değerle (by-value), diziler adresle aktarılır.

## 🛠️ Derleme ve Çalıştırma

### GCC (Terminal) ile
```bash
gcc main_2.c -o cpu_zamanlayici
./cpu_zamanlayici

Surec sayisi (1-10): 4
P1 gelis zamani: 0
P1 CPU suresi: 5
P2 gelis zamani: 1
P2 CPU suresi: 3
P3 gelis zamani: 2
P3 CPU suresi: 2
P4 gelis zamani: 4
P4 CPU suresi: 4
Zaman dilimi (quantum): 2

===== 1. Algoritma: FCFS =====
Gantt:
[P1 0-5] [P2 5-8] [P3 8-10] [P4 10-14] 

Surec Gelis CPU Bitis Donus Bekleme
P1    0     5   5     5     0      
P2    1     3   8     7     4      
P3    2     2   10    8     6      
P4    4     4   14    10    6      

Ortalama bekleme: 4.00
Ortalama donus  : 7.50
Baglam degisimi : 3

===== 2. Algoritma: SJF =====
Gantt:
[P1 0-5] [P3 5-7] [P2 7-10] [P4 10-14] 

Surec Gelis CPU Bitis Donus Bekleme
P1    0     5   5     5     0      
P2    1     3   10    9     6      
P3    2     2   7     5     3      
P4    4     4   14    10    6      

Ortalama bekleme: 3.75
Ortalama donus  : 7.25
Baglam degisimi : 3

===== 3. Algoritma: Round Robin =====
Gantt:
[P1 0-2] [P2 2-4] [P3 4-6] [P4 6-8] [P1 8-10] [P2 10-11] 
[P4 11-13] [P1 13-14] 

Surec Gelis CPU Bitis Donus Bekleme
P1    0     5   14    14    9      
P2    1     3   11    10    7      
P3    2     2   6     4     2      
P4    4     4   13    9     5      

Ortalama bekleme: 5.75
Ortalama donus  : 9.25
Baglam degisimi : 7

===== KARSILASTIRMA (ortalama bekleme) =====
FCFS: 4.00 | SJF: 3.75 | Round Robin: 5.75
En dusuk: SJF
