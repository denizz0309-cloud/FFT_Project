# Görüntü ve Sinyal İşleme Projesi

Bu proje, C++ ve OpenCV kullanılarak sinyal ve görüntü işleme konularını uygulamalı olarak incelemek amacıyla hazırlanmıştır. Projede sinüzoidal sinyal üretimi, Ayrık Fourier Dönüşümü (DFT), ters DFT, gürültü ekleme, filtreleme, frekans analizi ve görüntü benzerliği ölçümü gerçekleştirilir.

## Kullanılan Teknolojiler

- Programlama dili: C++
- Görüntü işleme kütüphanesi: OpenCV 4.14.0
- Geliştirme ortamı: Microsoft Visual Studio
- Platform: Windows, x64

## Proje Dosya Yapısı

```text
FFT_Project/
├── images/
│   ├── architecture.jpg
│   └── nature.jpg
├── main.cpp
├── FFT_Project.sln
├── FFT_Project.vcxproj
└── README.md
```

Program, görüntüleri `images/architecture.jpg` ve `images/nature.jpg` yollarından yükler.

## Kurulum ve Çalıştırma

1. Projeyi bilgisayarınıza indirin.
2. `FFT_Project.sln` dosyasını Visual Studio ile açın.
3. OpenCV 4.14.0 kurulumunu ve proje yollarını yapılandırın.
4. Platformu x64 olarak seçin.
5. `images` klasörünün çalışma dizininde bulunduğunu kontrol edin.
6. Projeyi derleyip `Ctrl + F5` ile çalıştırın.

## Uygulanan Çalışmalar

### 1. Sinüzoidal Sinyal Üretimi ve DFT

- 512 örnekli sinüzoidal sinyal oluşturulur.
- Genlik: 2
- Frekans: 10
- Faz: 0
- DFT ile frekans dönüşümü yapılır.
- Genlik spektrumu hesaplanır.
- Ters DFT ile sinyal yeniden oluşturulur.

### 2. Rastgele Vektör ve Gaussian Gürültüsü

- 512 elemanlı, 0–1 aralığında rastgele vektör oluşturulur.
- Ortalama 0 ve standart sapma 0.10 olan Gaussian gürültüsü eklenir.
- Orijinal ve gürültülü vektörler karşılaştırılır.

### 3. Gaussian ve Median Filtreleme

İki görüntüye de aşağıdaki filtreler uygulanır:

- Gaussian Blur: 7 × 7 çekirdek, sigma = 1.5
- Median Blur: 7 × 7 çekirdek

### 4. Görüntülerde 2 Boyutlu DFT ve Ters DFT

- Görüntüler gri tonlamaya dönüştürülür.
- DFT için uygun boyutlarda sıfır dolgusu uygulanır.
- 2 boyutlu DFT ile frekans spektrumu hesaplanır.
- Ters DFT ile görüntüler yeniden oluşturulur.
- Ortalama mutlak piksel hatası hesaplanır.

### 5. İki Sinüzoidal Sinyalin Frekans Analizi

| Sinyal | Genlik | Frekans | Faz |
|---|---:|---:|---:|
| Sinyal 1 | 12 | 50 | 0 |
| Sinyal 2 | 5 | 30 | 0 |

- Sinyaller ayrı ayrı üretilir ve DFT analizleri yapılır.
- İki sinyal toplanarak birleşik sinyal oluşturulur.
- Birleşik sinyalin frekans spektrumu incelenir.

### 6. Frekans Eşik Filtresi

- Eşik değeri 100 olarak belirlenmiştir.
- Genliği eşik değerinin altında kalan frekans bileşenleri sıfırlanır.
- Ters DFT ile filtrelenmiş sinyal oluşturulur.
- Ortalama yeniden oluşturma hatası hesaplanır.

### 7. İki Boyutlu DFT Fonksiyonu ve Harmonik Matris

- Görüntüyü girdi olarak alan 2 boyutlu DFT fonksiyonu oluşturulmuştur.
- Genlik (harmonik) matrisi hesaplanır.
- Logaritmik ölçekleme uygulanır.
- Sıfır frekans bileşeni fftshift mantığıyla merkeze taşınır.
- Harmonik matris normalize edilerek gösterilir.

### 8. Gaussian ve Salt & Pepper Gürültüsü

İki görüntüye iki farklı gürültü türü uygulanır:

- Gaussian gürültüsü: Ortalama 0, standart sapma 20
- Salt & Pepper gürültüsü: %5 gürültü oranı

Gürültülü görüntülerin harmonik matrisleri hesaplanır ve orijinal matrislerle karşılaştırılır.

Karşılaştırmada:
- Ortalama mutlak fark
- Göreceli fark yüzdesi
- Orijinal harmonik matrisin L2 normu
- Gürültülü harmonik matrisin L2 normu

hesaplanır.

### 9. Gürültülü Görüntülerde Ters DFT ve ZNCC

- Gürültülü görüntülerin DFT dönüşümleri hesaplanır.
- Ters DFT ile görüntüler yeniden oluşturulur.
- Orijinal ve yeniden oluşturulan görüntüler ZNCC metriğiyle karşılaştırılır.

Örnek bir çalıştırmadan alınan sonuçlar:

| Karşılaştırma | ZNCC |
|---|---:|
| Architecture – Gaussian | 0.980234 |
| Architecture – Salt & Pepper | 0.889946 |
| Nature – Gaussian | 0.980985 |
| Nature – Salt & Pepper | 0.894098 |

ZNCC değerinin 1'e yaklaşması görüntüler arasındaki benzerliğin yüksek olduğunu gösterir. Gürültü rastgele üretildiğinden sonuçlar her çalıştırmada değişebilir.

### 10. Frekans Alanında Görüntü Filtreleme

İki görüntüye dört farklı filtre uygulanır:

| Filtre | Parametre | Etkisi |
|---|---|---|
| Low-pass | 30 | Yüksek frekansları bastırır, görüntüyü yumuşatır. |
| High-pass | 30 | Düşük frekansları bastırır, kenarları ve ayrıntıları vurgular. |
| Band-pass | 20–70 | Belirlenen frekans aralığını korur. |
| Band-reject | 20–70 | Belirlenen frekans aralığını bastırır. |

Filtreler frekans alanında karmaşık DFT bileşenlerine maske uygulanarak gerçekleştirilir. Ters DFT ile filtrelenmiş görüntüler elde edilir.

## Kullanılan Görüntüler

- `architecture.jpg`
- `nature.jpg`

Görüntüler program içerisinde sırasıyla 1024 × 685 ve 1024 × 640 boyutlarına yeniden ölçeklendirilir.

## Sonuç

Bu projede sinyal ve görüntülerin frekans alanındaki davranışları OpenCV kullanılarak incelenmiştir. DFT ve ters DFT dönüşümleri, farklı gürültü türleri, uzamsal filtreler, frekans alanı filtreleri ve ZNCC benzerlik ölçümü uygulanmıştır.

Proje, farklı filtrelerin görüntü üzerindeki etkilerini ve gürültünün frekans spektrumuna yansımasını karşılaştırmalı olarak gözlemlemeyi amaçlamaktadır.
