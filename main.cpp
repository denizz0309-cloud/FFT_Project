
#include <iostream>
#include <vector>
#include <cmath>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

const double PI = 3.14159265358979323846;

// SINUSOIDAL SINYAL
void generateSinusoid(vector<float>& signal,
    double amplitude, double frequency, double phase)
{
    int N = (int)signal.size();

    for (int i = 0; i < N; i++)
        signal[i] = (float)(amplitude *
            sin(2.0 * PI * frequency * i / N + phase));
}

// SINYAL GRAFIGI
Mat drawSignal(const vector<float>& data, const string& title)
{
    int width = 900, height = 400;
    int N = (int)data.size();

    Mat graph(height, width, CV_8UC3, Scalar(255, 255, 255));

    line(graph, Point(0, height / 2),
        Point(width, height / 2), Scalar(0, 0, 0), 1);

    for (int i = 1; i < N; i++)
    {
        int x1 = (i - 1) * width / N;
        int x2 = i * width / N;

        int y1 = height / 2 - (int)(data[i - 1] * 8);
        int y2 = height / 2 - (int)(data[i] * 8);

        y1 = max(0, min(height - 1, y1));
        y2 = max(0, min(height - 1, y2));

        line(graph, Point(x1, y1), Point(x2, y2),
            Scalar(255, 0, 0), 2);
    }

    putText(graph, title, Point(20, 30),
        FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 0, 0), 2);

    return graph;
}

// VEKTOR GRAFIGI
Mat drawVector(const vector<float>& data, const string& title)
{
    int width = 900, height = 400;
    int N = (int)data.size();

    Mat graph(height, width, CV_8UC3, Scalar(255, 255, 255));

    for (int i = 1; i < N; i++)
    {
        int x1 = (i - 1) * width / N;
        int x2 = i * width / N;

        int y1 = height - 40 - (int)(data[i - 1] * 100);
        int y2 = height - 40 - (int)(data[i] * 100);

        y1 = max(0, min(height - 1, y1));
        y2 = max(0, min(height - 1, y2));

        line(graph, Point(x1, y1), Point(x2, y2),
            Scalar(255, 0, 0), 2);
    }

    putText(graph, title, Point(20, 30),
        FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 0, 0), 2);

    return graph;
}

// VEKTOR DFT
Mat calculateDFT(const vector<float>& signal)
{
    int N = (int)signal.size();
    Mat input(N, 1, CV_32F);

    for (int i = 0; i < N; i++)
        input.at<float>(i, 0) = signal[i];

    Mat planes[] = {
        input,
        Mat::zeros(input.size(), CV_32F)
    };

    Mat complexInput, complexOutput;
    merge(planes, 2, complexInput);
    dft(complexInput, complexOutput);

    return complexOutput;
}

// FREKANS SPEKTRUMU
Mat calculateMagnitudeSpectrum(const Mat& complexDFT)
{
    Mat planes[2];
    split(complexDFT, planes);

    Mat magnitudeResult;
    magnitude(planes[0], planes[1], magnitudeResult);

    magnitudeResult += Scalar::all(1);
    log(magnitudeResult, magnitudeResult);

    normalize(magnitudeResult, magnitudeResult,
        0, 255, NORM_MINMAX);

    Mat spectrum;
    magnitudeResult.convertTo(spectrum, CV_8U);

    return spectrum;
}

// 1D FREKANS SPEKTRUMUNU YATAY GRAFIK OLARAK GOSTER
Mat drawSpectrumGraph(const Mat& spectrum, const string& title)
{
    Mat graph(400, 900, CV_8UC3, Scalar(255, 255, 255));

    int N = spectrum.rows * spectrum.cols;
    if (N < 2)
        return graph;

    vector<float> values(N);

    for (int i = 0; i < N; i++)
    {
        int row = (spectrum.cols == 1) ? i : 0;
        int col = (spectrum.cols == 1) ? 0 : i;
        values[i] = (float)spectrum.at<uchar>(row, col);
    }

    line(graph, Point(0, 350), Point(900, 350),
        Scalar(0, 0, 0), 1);

    for (int i = 1; i < N; i++)
    {
        int x1 = (i - 1) * 899 / (N - 1);
        int x2 = i * 899 / (N - 1);

        int y1 = 350 - (int)(values[i - 1] * 1.1f);
        int y2 = 350 - (int)(values[i] * 1.1f);

        y1 = max(40, min(350, y1));
        y2 = max(40, min(350, y2));

        line(graph, Point(x1, y1), Point(x2, y2),
            Scalar(255, 0, 0), 2);
    }

    putText(graph, title, Point(20, 30),
        FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 0, 0), 2);

    putText(graph, "Frequency bin", Point(390, 385),
        FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 0), 1);

    return graph;
}

// TERS DFT
vector<float> inverseDFT(const Mat& complexDFT)
{
    Mat restored;
    idft(complexDFT, restored, DFT_SCALE | DFT_REAL_OUTPUT);

    vector<float> result(restored.rows);

    for (int i = 0; i < restored.rows; i++)
        result[i] = restored.at<float>(i, 0);

    return result;
}

// RASTGELE VEKTOR
vector<float> generateRandomVector(int N)
{
    RNG rng(12345);
    vector<float> data(N);

    for (int i = 0; i < N; i++)
        data[i] = rng.uniform(0.0f, 1.0f);

    return data;
}

// GAUSSIAN GURULTU
vector<float> addGaussianNoise(
    const vector<float>& original, double mean, double stdDev)
{
    RNG rng(getTickCount());
    vector<float> noisy = original;

    for (int i = 0; i < (int)noisy.size(); i++)
        noisy[i] += (float)(rng.gaussian(stdDev) + mean);

    return noisy;
}

// GORUNTU 2D DFT
Mat calculateImageDFT(const Mat& grayImage, Mat& complexOutput)
{
    Mat floatImage;
    grayImage.convertTo(floatImage, CV_32F);

    int optimalRows = getOptimalDFTSize(floatImage.rows);
    int optimalCols = getOptimalDFTSize(floatImage.cols);

    Mat padded;
    copyMakeBorder(floatImage, padded,
        0, optimalRows - floatImage.rows,
        0, optimalCols - floatImage.cols,
        BORDER_CONSTANT, Scalar::all(0));

    Mat planes[] = {
        padded,
        Mat::zeros(padded.size(), CV_32F)
    };

    Mat complexInput;
    merge(planes, 2, complexInput);
    dft(complexInput, complexOutput);

    split(complexOutput, planes);

    Mat magnitudeResult;
    magnitude(planes[0], planes[1], magnitudeResult);

    magnitudeResult += Scalar::all(1);
    log(magnitudeResult, magnitudeResult);

    int cx = magnitudeResult.cols / 2;
    int cy = magnitudeResult.rows / 2;

    Mat q0(magnitudeResult, Rect(0, 0, cx, cy));
    Mat q1(magnitudeResult, Rect(cx, 0, cx, cy));
    Mat q2(magnitudeResult, Rect(0, cy, cx, cy));
    Mat q3(magnitudeResult, Rect(cx, cy, cx, cy));

    Mat temp;
    q0.copyTo(temp);
    q3.copyTo(q0);
    temp.copyTo(q3);

    q1.copyTo(temp);
    q2.copyTo(q1);
    temp.copyTo(q2);

    normalize(magnitudeResult, magnitudeResult,
        0, 255, NORM_MINMAX);

    Mat spectrum;
    magnitudeResult.convertTo(spectrum, CV_8U);

    return spectrum;
}


// 7. 2 BOYUTLU DFT - MERKEZLENMIS HARMONIK MATRISI DONDURUR
Mat twoDimensionalDFT(const Mat& inputImage)
{
    Mat grayImage;

    if (inputImage.channels() == 3)
        cvtColor(inputImage, grayImage, COLOR_BGR2GRAY);
    else
        grayImage = inputImage.clone();

    Mat floatImage;
    grayImage.convertTo(floatImage, CV_32F);

    Mat planes[] = {
        floatImage,
        Mat::zeros(floatImage.size(), CV_32F)
    };

    Mat complexInput, complexOutput;
    merge(planes, 2, complexInput);
    dft(complexInput, complexOutput);

    split(complexOutput, planes);

    Mat harmonicMatrix;
    magnitude(planes[0], planes[1], harmonicMatrix);

    harmonicMatrix += Scalar::all(1);
    log(harmonicMatrix, harmonicMatrix);

    // Sifir frekans bilesenini goruntunun merkezine tasi (fftshift)
    Mat centered = Mat::zeros(harmonicMatrix.size(), CV_32F);
    int rowShift = harmonicMatrix.rows / 2;
    int colShift = harmonicMatrix.cols / 2;

    for (int y = 0; y < harmonicMatrix.rows; y++)
    {
        for (int x = 0; x < harmonicMatrix.cols; x++)
        {
            int newY = (y + rowShift) % harmonicMatrix.rows;
            int newX = (x + colShift) % harmonicMatrix.cols;

            centered.at<float>(newY, newX) =
                harmonicMatrix.at<float>(y, x);
        }
    }

    normalize(centered, centered, 0, 255, NORM_MINMAX);

    return centered;
}


// 8A. GAUSSIAN GURULTU EKLEME FONKSIYONU
// Gurultu matrisi, giris goruntusuyle ayni kanal sayisinda olusturulur.
Mat addGaussianImageNoise(const Mat& inputImage, double mean, double stdDev)
{
    Mat floatImage;
    inputImage.convertTo(floatImage, CV_32F);

    Mat noise(inputImage.size(), CV_MAKETYPE(CV_32F, inputImage.channels()));
    RNG rng(getTickCount());
    rng.fill(noise, RNG::NORMAL, mean, stdDev);

    Mat noisyFloat;
    add(floatImage, noise, noisyFloat);

    Mat noisyImage;
    noisyFloat.convertTo(noisyImage, inputImage.type());

    return noisyImage;
}


// 8B. SALT AND PEPPER GURULTU EKLEME FONKSIYONU
// noiseRatio parametresi gurultulu piksel oranini belirler.
Mat addSaltAndPepperNoise(const Mat& inputImage, double noiseRatio)
{
    Mat noisyImage = inputImage.clone();

    noiseRatio = max(0.0, min(1.0, noiseRatio));

    int totalPixels = inputImage.rows * inputImage.cols;
    int noisyPixelCount = (int)(totalPixels * noiseRatio);

    RNG rng(getTickCount());

    for (int i = 0; i < noisyPixelCount; i++)
    {
        int y = rng.uniform(0, noisyImage.rows);
        int x = rng.uniform(0, noisyImage.cols);

        // Pikselin yarisi beyaz (salt), yarisi siyah (pepper) yapilir.
        uchar value = (rng.uniform(0, 2) == 0) ? 0 : 255;

        if (noisyImage.channels() == 1)
        {
            noisyImage.at<uchar>(y, x) = value;
        }
        else
        {
            noisyImage.at<Vec3b>(y, x) = Vec3b(value, value, value);
        }
    }

    return noisyImage;
}


// 8C. ORIJINAL VE GURULTULU HARMONIK MATRÝSLERÝNÝ KARSILASTIR
void compareHarmonicMatrices(
    const Mat& originalMatrix,
    const Mat& noisyMatrix,
    const string& noiseName)
{
    if (originalMatrix.size() != noisyMatrix.size())
    {
        cout << noiseName << " karsilastirilamadi: matris boyutlari farkli." << endl;
        return;
    }

    Mat difference;
    absdiff(originalMatrix, noisyMatrix, difference);

    Scalar meanDifference = mean(difference);
    double originalEnergy = norm(originalMatrix, NORM_L2);
    double noisyEnergy = norm(noisyMatrix, NORM_L2);

    double relativeDifference = 0.0;
    if (originalEnergy > 0.0)
        relativeDifference = (norm(difference, NORM_L2) / originalEnergy) * 100.0;

    cout << "\n" << noiseName << " harmonik matrisi karsilastirmasi:" << endl;
    cout << "Ortalama mutlak fark: " << meanDifference[0] << endl;
    cout << "Orijinal matrise gore goreceli fark: "
        << relativeDifference << " %" << endl;
    cout << "Orijinal harmonik enerji normu: " << originalEnergy << endl;
    cout << "Gurultulu harmonik enerji normu: " << noisyEnergy << endl;
}

// GORUNTU TERS DFT
Mat reconstructImage(const Mat& complexDFT, Size originalSize)
{
    Mat restored;

    idft(complexDFT, restored,
        DFT_SCALE | DFT_REAL_OUTPUT);

    Mat cropped = restored(
        Rect(0, 0, originalSize.width, originalSize.height));

    Mat result;
    cropped.convertTo(result, CV_8U);

    return result;
}

// GORUNTU HATA HESABI
double calculateImageError(const Mat& original, const Mat& restored)
{
    Mat difference;
    absdiff(original, restored, difference);
    return mean(difference)[0];
}

// 6. FREKANS ESÝK FILTRESI
Mat applyFrequencyThreshold(const Mat& complexDFT, double threshold)
{
    Mat filtered = complexDFT.clone();

    Mat planes[2];
    split(filtered, planes);

    for (int i = 0; i < planes[0].rows; i++)
    {
        float realValue = planes[0].at<float>(i, 0);
        float imaginaryValue = planes[1].at<float>(i, 0);

        double magnitudeValue = sqrt(
            realValue * realValue +
            imaginaryValue * imaginaryValue);

        if (magnitudeValue < threshold)
        {
            planes[0].at<float>(i, 0) = 0.0f;
            planes[1].at<float>(i, 0) = 0.0f;
        }
    }

    merge(planes, 2, filtered);

    return filtered;
}


// 9A. GORUNTUNUN KOMPLEKS 2 BOYUTLU DFT'SINI HESAPLA
Mat calculateImageComplexDFT(const Mat& inputImage)
{
    Mat grayImage;

    if (inputImage.channels() == 3)
        cvtColor(inputImage, grayImage, COLOR_BGR2GRAY);
    else
        grayImage = inputImage.clone();

    Mat floatImage;
    grayImage.convertTo(floatImage, CV_32F);

    Mat complexImage;
    dft(floatImage, complexImage, DFT_COMPLEX_OUTPUT);

    return complexImage;
}

// 9B. KOMPLEKS DFT'DEN TERS DFT ILE GORUNTUYU YENIDEN OLUSTUR
Mat reconstructNoisyImage(const Mat& noisyImage)
{
    Mat complexDFT = calculateImageComplexDFT(noisyImage);

    Mat restoredFloat;
    idft(complexDFT, restoredFloat, DFT_SCALE | DFT_REAL_OUTPUT);

    Mat restoredImage;
    restoredFloat.convertTo(restoredImage, CV_8U);

    return restoredImage;
}

// 9C. ZERO MEAN NORMALIZED CROSS CORRELATION (ZNCC)
double calculateZNCC(const Mat& firstImage, const Mat& secondImage)
{
    if (firstImage.size() != secondImage.size())
        return 0.0;

    Mat firstGray, secondGray;

    if (firstImage.channels() == 3)
        cvtColor(firstImage, firstGray, COLOR_BGR2GRAY);
    else
        firstGray = firstImage.clone();

    if (secondImage.channels() == 3)
        cvtColor(secondImage, secondGray, COLOR_BGR2GRAY);
    else
        secondGray = secondImage.clone();

    Mat firstFloat, secondFloat;
    firstGray.convertTo(firstFloat, CV_32F);
    secondGray.convertTo(secondFloat, CV_32F);

    Scalar firstMean = mean(firstFloat);
    Scalar secondMean = mean(secondFloat);

    Mat firstZeroMean = firstFloat - firstMean[0];
    Mat secondZeroMean = secondFloat - secondMean[0];

    double numerator = firstZeroMean.dot(secondZeroMean);
    double denominator =
        norm(firstZeroMean, NORM_L2) * norm(secondZeroMean, NORM_L2);

    if (denominator < 1e-12)
        return 0.0;

    return numerator / denominator;
}


// 10A. 2 BOYUTLU FREKANS ALANINDA FILTRE UYGULA
// Filtre turleri: low-pass, high-pass, band-pass, band-reject.
Mat applyFrequencyDomainFilter(
    const Mat& inputImage,
    const string& filterType,
    float lowCutoff,
    float highCutoff)
{
    Mat grayImage;

    if (inputImage.channels() == 3)
        cvtColor(inputImage, grayImage, COLOR_BGR2GRAY);
    else
        grayImage = inputImage.clone();

    Mat floatImage;
    grayImage.convertTo(floatImage, CV_32F);

    Mat complexDFT;
    dft(floatImage, complexDFT, DFT_COMPLEX_OUTPUT);

    // DFT'nin sifir frekansi sol ust kosede bulunur.
    // Mesafe hesabini frekans duzlemindeki bu yerlesime gore yapiyoruz.
    Mat planes[2];
    split(complexDFT, planes);

    for (int y = 0; y < complexDFT.rows; y++)
    {
        int fy = min(y, complexDFT.rows - y);

        for (int x = 0; x < complexDFT.cols; x++)
        {
            int fx = min(x, complexDFT.cols - x);
            float distance = sqrt((float)(fx * fx + fy * fy));

            float maskValue = 1.0f;

            if (filterType == "low-pass")
                maskValue = (distance <= lowCutoff) ? 1.0f : 0.0f;
            else if (filterType == "high-pass")
                maskValue = (distance >= lowCutoff) ? 1.0f : 0.0f;
            else if (filterType == "band-pass")
                maskValue = (distance >= lowCutoff && distance <= highCutoff)
                ? 1.0f : 0.0f;
            else if (filterType == "band-reject")
                maskValue = (distance < lowCutoff || distance > highCutoff)
                ? 1.0f : 0.0f;

            planes[0].at<float>(y, x) *= maskValue;
            planes[1].at<float>(y, x) *= maskValue;
        }
    }

    merge(planes, 2, complexDFT);

    Mat restoredFloat;
    idft(complexDFT, restoredFloat, DFT_SCALE | DFT_REAL_OUTPUT);

    Mat restoredImage;
    restoredFloat.convertTo(restoredImage, CV_8U);

    return restoredImage;
}

int main()
{
    // GORUNTULERI YUKLE
    Mat architecture = imread("images/architecture.jpg");
    Mat nature = imread("images/nature.jpg");

    if (architecture.empty() || nature.empty())
    {
        cout << "Goruntuler yuklenemedi!" << endl;
        return -1;
    }

    resize(architecture, architecture, Size(1024, 685));
    resize(nature, nature, Size(1024, 640));

    cout << "Goruntuler basariyla yuklendi." << endl;

    const int N = 512;

    // 1. SINUSOIDAL SINYAL
    vector<float> signal(N);
    generateSinusoid(signal, 2.0, 10.0, 0.0);

    Mat originalGraph = drawSignal(signal, "Original Sinusoidal Signal");
    Mat frequencyDomain = calculateDFT(signal);
    Mat spectrum = calculateMagnitudeSpectrum(frequencyDomain);

    vector<float> restoredSignal = inverseDFT(frequencyDomain);
    Mat restoredGraph = drawSignal(restoredSignal, "Reconstructed Signal");

    cout << "\n1. Sinusoidal sinyal ve DFT tamamlandi." << endl;

    // 2. GURULTULU VEKTOR
    vector<float> originalVector = generateRandomVector(N);
    vector<float> noisyVector = addGaussianNoise(originalVector, 0.0, 0.10);

    Mat originalVectorGraph = drawVector(originalVector, "Original Random Vector");
    Mat noisyVectorGraph = drawVector(noisyVector, "Gaussian Noisy Vector");

    cout << "2. Gaussian gurultulu vektor tamamlandi." << endl;

    // 3. GAUSSIAN VE MEDIAN FILTRE
    Mat architectureGaussian, architectureMedian;
    Mat natureGaussian, natureMedian;

    GaussianBlur(architecture, architectureGaussian, Size(7, 7), 1.5);
    medianBlur(architecture, architectureMedian, 7);

    GaussianBlur(nature, natureGaussian, Size(7, 7), 1.5);
    medianBlur(nature, natureMedian, 7);

    cout << "3. Gaussian ve Median filtreleme tamamlandi." << endl;

    // 4. 2D DFT VE TERS DFT
    Mat architectureGray, natureGray;

    cvtColor(architecture, architectureGray, COLOR_BGR2GRAY);
    cvtColor(nature, natureGray, COLOR_BGR2GRAY);

    Mat architectureComplex, natureComplex;

    Mat architectureSpectrum =
        calculateImageDFT(architectureGray, architectureComplex);

    Mat natureSpectrum =
        calculateImageDFT(natureGray, natureComplex);

    Mat architectureRestored =
        reconstructImage(architectureComplex, architectureGray.size());

    Mat natureRestored =
        reconstructImage(natureComplex, natureGray.size());

    double architectureError =
        calculateImageError(architectureGray, architectureRestored);

    double natureError =
        calculateImageError(natureGray, natureRestored);

    cout << "4. 2D DFT ve ters DFT tamamlandi." << endl;
    cout << "Architecture piksel hatasi: " << architectureError << endl;
    cout << "Nature piksel hatasi: " << natureError << endl;


    // 7. 2 BOYUTLU DFT FONKSIYONU - HARMONIK MATRISI
    Mat architectureHarmonicMatrix = twoDimensionalDFT(architecture);
    Mat natureHarmonicMatrix = twoDimensionalDFT(nature);

    Mat architectureHarmonicDisplay, natureHarmonicDisplay;
    architectureHarmonicMatrix.convertTo(
        architectureHarmonicDisplay, CV_8U);
    natureHarmonicMatrix.convertTo(
        natureHarmonicDisplay, CV_8U);

    cout << "\n7. 2 boyutlu DFT fonksiyonu calistirildi." << endl;
    cout << "Architecture harmonik matrisi: "
        << architectureHarmonicMatrix.cols << " x "
        << architectureHarmonicMatrix.rows << endl;
    cout << "Nature harmonik matrisi: "
        << natureHarmonicMatrix.cols << " x "
        << natureHarmonicMatrix.rows << endl;


    // 8. GAUSSIAN VE SALT & PEPPER GURULTUSU
    // Parametreler: Gaussian standart sapma = 20,
    // Salt & Pepper gürültü oraný = %5.
    Mat architectureGaussianNoise =
        addGaussianImageNoise(architecture, 0.0, 20.0);
    Mat natureGaussianNoise =
        addGaussianImageNoise(nature, 0.0, 20.0);

    Mat architectureSaltPepper =
        addSaltAndPepperNoise(architecture, 0.05);
    Mat natureSaltPepper =
        addSaltAndPepperNoise(nature, 0.05);

    // Gurultulu goruntulerin harmonik matrisleri
    Mat architectureGaussianHarmonic =
        twoDimensionalDFT(architectureGaussianNoise);
    Mat natureGaussianHarmonic =
        twoDimensionalDFT(natureGaussianNoise);

    Mat architectureSaltPepperHarmonic =
        twoDimensionalDFT(architectureSaltPepper);
    Mat natureSaltPepperHarmonic =
        twoDimensionalDFT(natureSaltPepper);


    // Orijinal harmonik matrislerle karsilastirma
    compareHarmonicMatrices(
        architectureHarmonicMatrix,
        architectureGaussianHarmonic,
        "Architecture - Gaussian");

    compareHarmonicMatrices(
        architectureHarmonicMatrix,
        architectureSaltPepperHarmonic,
        "Architecture - Salt & Pepper");

    compareHarmonicMatrices(
        natureHarmonicMatrix,
        natureGaussianHarmonic,
        "Nature - Gaussian");

    compareHarmonicMatrices(
        natureHarmonicMatrix,
        natureSaltPepperHarmonic,
        "Nature - Salt & Pepper");

    // Harmonik matrisleri 0-255 araliginda CV_32F olarak uretilir.
    // imshow icin 8-bit goruntuye ceviriyoruz.
    Mat architectureGaussianHarmonicDisplay;
    Mat natureGaussianHarmonicDisplay;
    Mat architectureSaltPepperHarmonicDisplay;
    Mat natureSaltPepperHarmonicDisplay;

    architectureGaussianHarmonic.convertTo(
        architectureGaussianHarmonicDisplay, CV_8U);
    natureGaussianHarmonic.convertTo(
        natureGaussianHarmonicDisplay, CV_8U);
    architectureSaltPepperHarmonic.convertTo(
        architectureSaltPepperHarmonicDisplay, CV_8U);
    natureSaltPepperHarmonic.convertTo(
        natureSaltPepperHarmonicDisplay, CV_8U);

    cout << "\n--- 8. GAUSSIAN VE SALT & PEPPER GURULTUSU ---" << endl;
    cout << "Gaussian standart sapma: 20" << endl;
    cout << "Salt & Pepper gurultu orani: %5" << endl;
    cout << "Architecture ve Nature goruntulerine iki gurultu turu eklendi." << endl;
    cout << "Gurultulu goruntulerin harmonik matrisleri hesaplandi." << endl;
    cout << "Orijinal ve gurultulu harmonik matrisleri karsilastirmaya hazir." << endl;


    // 9. GURULTULU GORUNTULERDE TERS DFT VE ZNCC
    Mat architectureGaussianRestored =
        reconstructNoisyImage(architectureGaussianNoise);
    Mat architectureSaltPepperRestored =
        reconstructNoisyImage(architectureSaltPepper);
    Mat natureGaussianRestored =
        reconstructNoisyImage(natureGaussianNoise);
    Mat natureSaltPepperRestored =
        reconstructNoisyImage(natureSaltPepper);

    // Orijinal goruntuler gri tonlamaya cevrilerek yeniden olusturulan
    // goruntulerle ayni boyut ve kanal yapisinda karsilastirilir.
    Mat architectureGrayForZNCC, natureGrayForZNCC;
    cvtColor(architecture, architectureGrayForZNCC, COLOR_BGR2GRAY);
    cvtColor(nature, natureGrayForZNCC, COLOR_BGR2GRAY);

    double architectureGaussianZNCC =
        calculateZNCC(architectureGrayForZNCC, architectureGaussianRestored);
    double architectureSaltPepperZNCC =
        calculateZNCC(architectureGrayForZNCC, architectureSaltPepperRestored);
    double natureGaussianZNCC =
        calculateZNCC(natureGrayForZNCC, natureGaussianRestored);
    double natureSaltPepperZNCC =
        calculateZNCC(natureGrayForZNCC, natureSaltPepperRestored);

    cout << "\n--- 9. TERS DFT VE ZNCC KARSILASTIRMASI ---" << endl;
    cout << "Architecture - Gaussian ZNCC: "
        << architectureGaussianZNCC << endl;
    cout << "Architecture - Salt & Pepper ZNCC: "
        << architectureSaltPepperZNCC << endl;
    cout << "Nature - Gaussian ZNCC: "
        << natureGaussianZNCC << endl;
    cout << "Nature - Salt & Pepper ZNCC: "
        << natureSaltPepperZNCC << endl;
    cout << "ZNCC degeri 1'e yaklastikca iki goruntu arasindaki benzerlik artar." << endl;


    // 10. LOW-PASS, HIGH-PASS, BAND-PASS VE BAND-REJECT FILTRELERI
    // Her iki goruntuye dort farkli frekans alani filtresi uygulanir.
    const float lowCutoff = 30.0f;
    const float bandLowCutoff = 20.0f;
    const float bandHighCutoff = 70.0f;

    Mat architectureLowPass = applyFrequencyDomainFilter(
        architecture, "low-pass", lowCutoff, bandHighCutoff);
    Mat architectureHighPass = applyFrequencyDomainFilter(
        architecture, "high-pass", lowCutoff, bandHighCutoff);
    Mat architectureBandPass = applyFrequencyDomainFilter(
        architecture, "band-pass", bandLowCutoff, bandHighCutoff);
    Mat architectureBandReject = applyFrequencyDomainFilter(
        architecture, "band-reject", bandLowCutoff, bandHighCutoff);

    Mat natureLowPass = applyFrequencyDomainFilter(
        nature, "low-pass", lowCutoff, bandHighCutoff);
    Mat natureHighPass = applyFrequencyDomainFilter(
        nature, "high-pass", lowCutoff, bandHighCutoff);
    Mat natureBandPass = applyFrequencyDomainFilter(
        nature, "band-pass", bandLowCutoff, bandHighCutoff);
    Mat natureBandReject = applyFrequencyDomainFilter(
        nature, "band-reject", bandLowCutoff, bandHighCutoff);

    cout << "\n--- 10. FREKANS ALANI FILTRELERI ---" << endl;
    cout << "Low-pass kesim frekansi: " << lowCutoff << endl;
    cout << "High-pass kesim frekansi: " << lowCutoff << endl;
    cout << "Band-pass araligi: " << bandLowCutoff
        << " - " << bandHighCutoff << endl;
    cout << "Band-reject araligi: " << bandLowCutoff
        << " - " << bandHighCutoff << endl;
    cout << "Architecture ve Nature goruntulerine dort filtre de uygulandi." << endl;
    cout << "Low-pass: yuksek frekanslari azaltir, goruntuyu yumusatir." << endl;
    cout << "High-pass: dusuk frekanslari azaltir, kenar ve ayrintilari vurgular." << endl;
    cout << "Band-pass: belirtilen frekans araligini korur." << endl;
    cout << "Band-reject: belirtilen frekans araligini bastirir." << endl;

    // 5. IKI SINYALIN FREKANS ANALIZI
    vector<float> signal1(N);
    vector<float> signal2(N);
    vector<float> combinedSignal(N);

    generateSinusoid(signal1, 12.0, 50.0, 0.0);
    generateSinusoid(signal2, 5.0, 30.0, 0.0);

    for (int i = 0; i < N; i++)
        combinedSignal[i] = signal1[i] + signal2[i];

    Mat signal1DFT = calculateDFT(signal1);
    Mat signal2DFT = calculateDFT(signal2);

    Mat signal1Spectrum = calculateMagnitudeSpectrum(signal1DFT);
    Mat signal2Spectrum = calculateMagnitudeSpectrum(signal2DFT);

    Mat combinedDFT = calculateDFT(combinedSignal);
    Mat combinedSpectrum = calculateMagnitudeSpectrum(combinedDFT);

    Mat signal1Graph = drawSignal(signal1, "Signal 1 - Frequency 50");
    Mat signal2Graph = drawSignal(signal2, "Signal 2 - Frequency 30");
    Mat combinedGraph = drawSignal(combinedSignal, "Combined Signal");

    cout << "\n5. Iki sinyalin frekans analizi tamamlandi." << endl;

    // 6. FREKANS ESÝK FILTRESI
    double threshold = 100.0;

    Mat filteredDFT =
        applyFrequencyThreshold(combinedDFT, threshold);

    Mat filteredSpectrum =
        calculateMagnitudeSpectrum(filteredDFT);

    vector<float> filteredSignal =
        inverseDFT(filteredDFT);

    Mat filteredSignalGraph =
        drawSignal(filteredSignal, "Filtered Signal");

    double reconstructionError = 0.0;

    for (int i = 0; i < N; i++)
    {
        reconstructionError += abs(
            combinedSignal[i] - filteredSignal[i]);
    }

    reconstructionError /= N;

    cout << "\n--- 6. FREKANS FILTRESI ---" << endl;
    cout << "Esik degeri: " << threshold << endl;
    cout << "Dusuk genlikli frekans bilesenleri filtrelendi." << endl;
    cout << "Ters DFT ile sinyal yeniden olusturuldu." << endl;
    cout << "Ortalama yeniden olusturma hatasi: "
        << reconstructionError << endl;

    // SONUCLARI GOSTER
    imshow("Architecture", architecture);
    imshow("Architecture Gaussian", architectureGaussian);
    imshow("Architecture Median", architectureMedian);

    imshow("Nature", nature);
    imshow("Nature Gaussian", natureGaussian);
    imshow("Nature Median", natureMedian);

    imshow("Original Signal", originalGraph);
    imshow("Frequency Spectrum", drawSpectrumGraph(spectrum, "Frequency Spectrum"));
    imshow("Restored Signal", restoredGraph);

    imshow("Original Random Vector", originalVectorGraph);
    imshow("Gaussian Noisy Vector", noisyVectorGraph);

    imshow("Architecture 2D DFT Spectrum", architectureSpectrum);
    imshow("Architecture Inverse DFT", architectureRestored);

    imshow("Nature 2D DFT Spectrum", natureSpectrum);
    imshow("Nature Inverse DFT", natureRestored);

    // 7. HARMONIK MATRISI GORUNTULERI
    imshow("Architecture 2D DFT Harmonic Matrix",
        architectureHarmonicDisplay);
    imshow("Nature 2D DFT Harmonic Matrix",
        natureHarmonicDisplay);


    // 8. GURULTULU GORUNTULER VE HARMONIK MATRÝSLERÝ
    imshow("Architecture Gaussian Noise", architectureGaussianNoise);
    imshow("Architecture Salt Pepper Noise", architectureSaltPepper);
    imshow("Nature Gaussian Noise", natureGaussianNoise);
    imshow("Nature Salt Pepper Noise", natureSaltPepper);

    imshow("Architecture Gaussian Harmonic",
        architectureGaussianHarmonicDisplay);
    imshow("Architecture Salt Pepper Harmonic",
        architectureSaltPepperHarmonicDisplay);
    imshow("Nature Gaussian Harmonic",
        natureGaussianHarmonicDisplay);
    imshow("Nature Salt Pepper Harmonic",
        natureSaltPepperHarmonicDisplay);


    // 9. TERS DFT ILE YENIDEN OLUSTURULAN GURULTULU GORUNTULER
    imshow("Architecture Gaussian Inverse DFT", architectureGaussianRestored);
    imshow("Architecture Salt Pepper Inverse DFT", architectureSaltPepperRestored);
    imshow("Nature Gaussian Inverse DFT", natureGaussianRestored);
    imshow("Nature Salt Pepper Inverse DFT", natureSaltPepperRestored);


    // 10. DORT FREKANS ALANI FILTRESININ SONUCLARI
    imshow("Architecture Low Pass", architectureLowPass);
    imshow("Architecture High Pass", architectureHighPass);
    imshow("Architecture Band Pass", architectureBandPass);
    imshow("Architecture Band Reject", architectureBandReject);

    imshow("Nature Low Pass", natureLowPass);
    imshow("Nature High Pass", natureHighPass);
    imshow("Nature Band Pass", natureBandPass);
    imshow("Nature Band Reject", natureBandReject);

    imshow("Signal 1", signal1Graph);
    imshow("Signal 1 DFT Spectrum", drawSpectrumGraph(signal1Spectrum, "Signal 1 DFT Spectrum"));

    imshow("Signal 2", signal2Graph);
    imshow("Signal 2 DFT Spectrum", drawSpectrumGraph(signal2Spectrum, "Signal 2 DFT Spectrum"));

    imshow("Combined Signal", combinedGraph);
    imshow("Combined DFT Spectrum", drawSpectrumGraph(combinedSpectrum, "Combined DFT Spectrum"));

    // 6. MADDE SONUCLARI
    imshow("Filtered DFT Spectrum", drawSpectrumGraph(filteredSpectrum, "Filtered DFT Spectrum"));
    imshow("Filtered Reconstructed Signal", filteredSignalGraph);

    waitKey(0);
    destroyAllWindows();

    return 0;
}
