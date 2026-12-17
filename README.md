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
