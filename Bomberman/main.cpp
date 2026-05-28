#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <optional>
#include <cmath>
#include <ctime>
#include <string>
#include <iostream>
#include <vector>

struct PowerUp
{
    sf::RectangleShape sekil;
    int tip;
};

using namespace std;

// Harita ayarlari
const unsigned int satir_sayisi = 9;
const unsigned int sutun_sayisi = 13;
const float kare_boyutu = 64.f;

enum HucreTipi
{
    BOS = 0,               // YEŞİL YOL
    KIRILAMAZ_DUVAR = 1,   // GRİ DUVAR
    KIRILABILIR_KUTU = 2   // KAHVERENGİ KUTU
};

int main()
{
    srand(time(NULL));

    // pencere
    sf::RenderWindow pencere(
        sf::VideoMode(
            sf::Vector2u(
                sutun_sayisi * kare_boyutu,
                satir_sayisi * kare_boyutu
            )
        ),
        "Bomberman"
    );

    pencere.setFramerateLimit(60);

    // DOKULARI TANIMLA VE YÜKLE
    sf::Texture oyuncuTexture;
    sf::Texture dusmanTexture;
    sf::Texture duvarTexture;
    sf::Texture kutuTexture;
    sf::Texture zeminTexture;
    sf::Texture bombaTexture;
    sf::Texture patlamaTexture;
    patlamaTexture.loadFromFile("assets/patlama.png");
    oyuncuTexture.loadFromFile("assets/oyuncu.png");
    dusmanTexture.loadFromFile("assets/dusman.png");
    duvarTexture.loadFromFile("assets/duvar.png");
    kutuTexture.loadFromFile("assets/kutu.png");
    zeminTexture.loadFromFile("assets/zemin.png");
    bombaTexture.loadFromFile("assets/bomba.png");

    // FONT
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        cout << "Font yuklenemedi!";
    }

    // YAZILAR
    sf::Text gameOver(font);
    gameOver.setString("GAME OVER");
    gameOver.setCharacterSize(60);
    gameOver.setFillColor(sf::Color::Red);
    gameOver.setPosition(sf::Vector2f(170.f, 180.f));

    sf::Text kazandin(font);
    kazandin.setString("KAZANDIN!");
    kazandin.setCharacterSize(60);
    kazandin.setFillColor(sf::Color::Green);
    kazandin.setPosition(sf::Vector2f(180.f, 180.f));

    sf::Text restart(font);
    restart.setString("R BAS - YENIDEN OYNA");
    restart.setCharacterSize(30);
    restart.setFillColor(sf::Color::White);
    restart.setPosition(sf::Vector2f(190.f, 320.f));

    sf::Text baslik(font);
    baslik.setString("BOMBERMAN");
    baslik.setCharacterSize(60);
    baslik.setFillColor(sf::Color::Yellow);
    baslik.setStyle(sf::Text::Bold);
    baslik.setPosition(sf::Vector2f(180.f, 100.f));

    sf::Text kolayYazi(font);
    kolayYazi.setString("1 - KOLAY");
    kolayYazi.setCharacterSize(35);
    kolayYazi.setFillColor(sf::Color::Green);
    kolayYazi.setPosition(sf::Vector2f(220.f, 260.f));

    sf::Text ortaYazi(font);
    ortaYazi.setString("2 - ORTA");
    ortaYazi.setCharacterSize(35);
    ortaYazi.setFillColor(sf::Color::Yellow);
    ortaYazi.setPosition(sf::Vector2f(220.f, 330.f));

    sf::Text zorYazi(font);
    zorYazi.setString("3 - ZOR");
    zorYazi.setCharacterSize(35);
    zorYazi.setFillColor(sf::Color::Red);
    zorYazi.setPosition(sf::Vector2f(220.f, 400.f));

    // HARITA (0=Yeşil Yol, 1=Gri Duvar, 2=Kahverengi Kutu)
    int harita[satir_sayisi][sutun_sayisi] =
    {
        {0,0,0,2,2,0,2,0,2,2,0,0,0},
        {0,1,2,1,2,1,0,1,2,1,2,1,0},
        {2,2,2,2,0,2,2,2,0,2,2,2,2},
        {0,1,2,1,2,1,2,1,2,1,2,1,0},
        {2,0,2,0,2,2,0,2,2,0,2,0,2},
        {0,1,2,1,2,1,2,1,2,1,2,1,0},
        {2,2,2,2,0,2,2,2,0,2,2,2,2},
        {0,1,2,1,2,1,0,1,2,1,2,1,0},
        {0,0,0,2,2,0,2,0,2,2,0,0,0}
    };

    
    sf::Vector2f oyuncuKonum(0.f, 0.f);
    float hiz = 4.f;

    sf::Sprite oyuncu(oyuncuTexture);
    oyuncu.setScale(
        sf::Vector2f(
            kare_boyutu / oyuncuTexture.getSize().x,
            kare_boyutu / oyuncuTexture.getSize().y
        )
    );

    // DUSMAN
    sf::Sprite dusman(dusmanTexture);
    dusman.setScale(
        sf::Vector2f(
            kare_boyutu / dusmanTexture.getSize().x,
            kare_boyutu / dusmanTexture.getSize().y
        )
    );
    
    sf::Vector2f dusmanKonum(11 * kare_boyutu, 8 * kare_boyutu);
    float dusmanHiz = 1.5f;
    int yonX = -1;
    int yonY = 0;

    // BOMBA
    sf::Sprite bomba(bombaTexture);
    bomba.setScale(
        sf::Vector2f(
            kare_boyutu / bombaTexture.getSize().x,
            kare_boyutu / bombaTexture.getSize().y
        )
    );
    bool bombaVar = false;
    sf::Vector2f bombaKonum;
    sf::Clock bombaSaat;

    // PATLAMA
    bool patlamaVar = false;
    sf::Clock patlamaSaat;
    sf::Sprite patlamaSprite(patlamaTexture);
    patlamaSprite.setScale(
        sf::Vector2f(
            kare_boyutu / patlamaTexture.getSize().x,
            kare_boyutu / patlamaTexture.getSize().y
        )
    );  
    std::vector<sf::Vector2i> patlamaHucreleri;

    
    bool oyuncuHayatta = true;
    bool dusmanHayatta = true;
    bool oyunKazandi = false;
    bool oyunBitti = false;
    bool oyunBasladi = false;
    int skor = 0;
    sf::Clock olumSaat;

    std::vector<PowerUp> poweruplar;
    int patlamaMenzili = 2;
    sf::Clock hizSaat;
    sf::Clock menzilSaat;
    bool hizAktif = false;
    bool menzilAktif = false;

    
    while (pencere.isOpen())
    {
        while (const std::optional<sf::Event> olay = pencere.pollEvent())
        {
            if (olay->is<sf::Event::Closed>())
            {
                pencere.close();
            }
        }

        // Oyun Bitti Ekranı
        if (oyunBitti)
        {
            pencere.clear(sf::Color(20, 20, 20));

            if (oyunKazandi) pencere.draw(kazandin);
            else pencere.draw(gameOver);

            pencere.draw(restart);
            pencere.display();

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
            {
                oyunBitti = false;
                oyunKazandi = false;
                oyuncuHayatta = true;
                dusmanHayatta = true;
                skor = 0;
                bombaVar = false;
                patlamaVar = false;

                oyuncuKonum = sf::Vector2f(0.f, 0.f); 
                dusmanKonum = sf::Vector2f(11 * kare_boyutu, 8 * kare_boyutu);00
                oyunBasladi = false;
            }
            continue;
        }

        // Menü Ekranı
        if (!oyunBasladi)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1)) { oyunBasladi = true; dusmanHiz = 1.5f; }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2)) { oyunBasladi = true; dusmanHiz = 2.5f; }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3)) { oyunBasladi = true; dusmanHiz = 4.f; }

            pencere.clear(sf::Color(20, 20, 20));
            pencere.draw(baslik);
            pencere.draw(kolayYazi);
            pencere.draw(ortaYazi);
            pencere.draw(zorYazi);
            pencere.display();
            continue;
        }

        //hareket
        float hareketX = 0.f;
        float hareketY = 0.f;

        if (oyunBasladi && oyuncuHayatta)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) hareketY -= hiz;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) hareketY += hiz;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) hareketX -= hiz;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) hareketX += hiz;
        }

       
        float carpismaBoyutu = kare_boyutu * 0.60f;
        float ofset = (kare_boyutu - carpismaBoyutu) / 2.f;

        
        if (hareketX != 0.f)
        {
            sf::Vector2f testX = oyuncuKonum;
            testX.x += hareketX;

            if (testX.x < 0.f) testX.x = 0.f;
            if (testX.x > (sutun_sayisi - 1) * kare_boyutu) testX.x = (sutun_sayisi - 1) * kare_boyutu;

            float sol = testX.x + ofset;
            float sag = testX.x + ofset + carpismaBoyutu;
            float ust = oyuncuKonum.y + ofset;
            float alt = oyuncuKonum.y + ofset + carpismaBoyutu;

            bool carpismaX = false;
            for (int r = static_cast<int>(ust / kare_boyutu); r <= static_cast<int>(alt / kare_boyutu); r++) {
                for (int c = static_cast<int>(sol / kare_boyutu); c <= static_cast<int>(sag / kare_boyutu); c++) {
                    if (r >= 0 && r < (int)satir_sayisi && c >= 0 && c < (int)sutun_sayisi) {
                        if (harita[r][c] != BOS) carpismaX = true; 
                }
            }
            if (!carpismaX) oyuncuKonum.x = testX.x;
        }

        if (hareketY != 0.f)
        {
            sf::Vector2f testY = oyuncuKonum;
            testY.y += hareketY;

            if (testY.y < 0.f) testY.y = 0.f;
            if (testY.y > (satir_sayisi - 1) * kare_boyutu) testY.y = (satir_sayisi - 1) * kare_boyutu;

            float sol = oyuncuKonum.x + ofset;
            float sag = oyuncuKonum.x + ofset + carpismaBoyutu;
            float ust = testY.y + ofset;
            float alt = testY.y + ofset + carpismaBoyutu;

            bool carpismaY = false;
            for (int r = static_cast<int>(ust / kare_boyutu); r <= static_cast<int>(alt / kare_boyutu); r++) {
                for (int c = static_cast<int>(sol / kare_boyutu); c <= static_cast<int>(sag / kare_boyutu); c++) {
                    if (r >= 0 && r < (int)satir_sayisi && c >= 0 && c < (int)sutun_sayisi) {
                        if (harita[r][c] != BOS) carpismaY = true;
                    }
                }
            }
            if (!carpismaY) oyuncuKonum.y = testY.y;
        }

        oyuncu.setPosition(oyuncuKonum);
        

        // Güçlendirmeler
        if (hizAktif && hizSaat.getElapsedTime().asSeconds() >= 5.f) { hiz = 4.f; hizAktif = false; }
        if (menzilAktif && menzilSaat.getElapsedTime().asSeconds() >= 7.f) { patlamaMenzili = 2; menzilAktif = false; }

        for (size_t i = 0; i < poweruplar.size(); i++)
        {
            if (oyuncu.getGlobalBounds().findIntersection(poweruplar[i].sekil.getGlobalBounds()))
            {
                if (poweruplar[i].tip == 0) { hiz = 7.f; hizAktif = true; hizSaat.restart(); }
                else if (poweruplar[i].tip == 1) { patlamaMenzili = 4; menzilAktif = true; menzilSaat.restart(); }
                poweruplar.erase(poweruplar.begin() + i);
                i--;
            }
        }

        // Düşman Hareket
        sf::Vector2f yeniDusmanKonum = dusmanKonum;
        yeniDusmanKonum.x += yonX * dusmanHiz;
        yeniDusmanKonum.y += yonY * dusmanHiz;

       
        float dCarpismaBoyutu = kare_boyutu * 0.90f;
        float dOfset = (kare_boyutu - dCarpismaBoyutu) / 2.f;

        float dSol = yeniDusmanKonum.x + dOfset;
        float dSag = yeniDusmanKonum.x + dOfset + dCarpismaBoyutu;
        float dUst = yeniDusmanKonum.y + dOfset;
        float dAlt = yeniDusmanKonum.y + dOfset + dCarpismaBoyutu;

        int dSolSutun = static_cast<int>(dSol / kare_boyutu);
        int dSagSutun = static_cast<int>(dSag / kare_boyutu);
        int dUstSatir = static_cast<int>(dUst / kare_boyutu);
        int dAltSatir = static_cast<int>(dAlt / kare_boyutu);

        bool dusmanCarpisti = false;

        
        for (int r = dUstSatir; r <= dAltSatir; r++)
        {
            for (int c = dSolSutun; c <= dSagSutun; c++)
            {
                if (r < 0 || r >= (int)satir_sayisi || c < 0 || c >= (int)sutun_sayisi || harita[r][c] != BOS)
                {
                    dusmanCarpisti = true;
                }
            }
        }
        if (!dusmanCarpisti)
        {
            dusmanKonum = yeniDusmanKonum;
        }
        else
        {
            int rastgele = rand() % 4;
            if (rastgele == 0) { yonX = 1; yonY = 0; }       // Sağ
            else if (rastgele == 1) { yonX = -1; yonY = 0; } // Sol
            else if (rastgele == 2) { yonX = 0; yonY = 1; }  // Aşağı
            else if (rastgele == 3) { yonX = 0; yonY = -1; } // Yukarı
        }
        dusman.setPosition(dusmanKonum);

        // Bomba Bırakma
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        {
            if (!bombaVar && !patlamaVar)
            {
                int bombaSatir = static_cast<int>((oyuncuKonum.y + kare_boyutu / 2.f) / kare_boyutu);
                int bombaSutun = static_cast<int>((oyuncuKonum.x + kare_boyutu / 2.f) / kare_boyutu);

                bombaKonum.x = bombaSutun * kare_boyutu;
                bombaKonum.y = bombaSatir * kare_boyutu;

                bombaVar = true;
                bombaSaat.restart();
            }
        }

        // Patlama ve Kutu Kırma
        if (bombaVar && bombaSaat.getElapsedTime().asSeconds() >= 3.f)
        {
            bombaVar = false;
            patlamaVar = true;
            patlamaSaat.restart();
            patlamaHucreleri.clear();

            int merkezSatir = static_cast<int>(bombaKonum.y / kare_boyutu);
            int merkezSutun = static_cast<int>(bombaKonum.x / kare_boyutu);

            patlamaHucreleri.push_back(sf::Vector2i(merkezSutun, merkezSatir));
            int yonler[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

            for (int i = 0; i < 4; i++)
            {
                for (int mesafe = 1; mesafe <= patlamaMenzili; mesafe++)
                {
                    int kontrolSutun = merkezSutun + (yonler[i][0] * mesafe);
                    int kontrolSatir = merkezSatir + (yonler[i][1] * mesafe);

                    if (kontrolSutun >= 0 && kontrolSutun < (int)sutun_sayisi && kontrolSatir >= 0 && kontrolSatir < (int)satir_sayisi)
                    {
                        if (harita[kontrolSatir][kontrolSutun] == KIRILAMAZ_DUVAR) break;
                        else if (harita[kontrolSatir][kontrolSutun] == KIRILABILIR_KUTU)
                        {
                            patlamaHucreleri.push_back(sf::Vector2i(kontrolSutun, kontrolSatir));
                            harita[kontrolSatir][kontrolSutun] = BOS;
                            skor += 10;

                            if (rand() % 100 < 30)
                            {
                                PowerUp yeniPower;
                                yeniPower.sekil.setSize(sf::Vector2f(kare_boyutu / 2.f, kare_boyutu / 2.f));
                                yeniPower.sekil.setPosition(sf::Vector2f(kontrolSutun * kare_boyutu + 16.f, kontrolSatir * kare_boyutu + 16.f));
                                yeniPower.tip = rand() % 2;
                                if (yeniPower.tip == 0) yeniPower.sekil.setFillColor(sf::Color::Cyan);
                                else yeniPower.sekil.setFillColor(sf::Color::Magenta);
                                poweruplar.push_back(yeniPower);
                            }
                            break;
                        }
                        else if (harita[kontrolSatir][kontrolSutun] == BOS)
                        {
                            patlamaHucreleri.push_back(sf::Vector2i(kontrolSutun, kontrolSatir));
                        }
                    }
                }
            }
        }

        if (patlamaVar && patlamaSaat.getElapsedTime().asSeconds() >= 0.5f)
        {
            patlamaVar = false;
            patlamaHucreleri.clear();
        }
        
        if (oyuncuHayatta && dusmanHayatta)
        {
            
            if (oyuncu.getGlobalBounds().findIntersection(dusman.getGlobalBounds()))
            {
                oyuncuHayatta = false;
                olumSaat.restart(); 
            }
        }
       K
        // Oyuncu Patlamaya Değdi mi
        if (patlamaVar && oyuncuHayatta)
        {
            int oyuncuSutun = static_cast<int>((oyuncuKonum.x + kare_boyutu / 2.f) / kare_boyutu);
            int oyuncuSatir = static_cast<int>((oyuncuKonum.y + kare_boyutu / 2.f) / kare_boyutu);

            for (const auto& hucre : patlamaHucreleri)
            {
                if (oyuncuSutun == hucre.x && oyuncuSatir == hucre.y)
                {
                    oyuncuHayatta = false;
                    olumSaat.restart();
                    break;
                }
            }
        }

        // Düşman Patlamaya Değdi mi
        if (patlamaVar && dusmanHayatta)
        {
            int dusmanSutun = static_cast<int>(dusmanKonum.x / kare_boyutu);
            int dusmanSatir = static_cast<int>(dusmanKonum.y / kare_boyutu);

            for (const auto& hucre : patlamaHucreleri)
            {
                if (dusmanSutun == hucre.x && dusmanSatir == hucre.y)
                {
                    dusmanHayatta = false;
                    skor += 100;
                    oyunKazandi = true;
                    oyunBitti = true;
                }
            }
        }

        if (!oyuncuHayatta)
        {
            oyuncu.setColor(sf::Color::Red);
            if (olumSaat.getElapsedTime().asSeconds() >= 2.f)
            {
                oyunBitti = true;
                skor = 0;
                bombaVar = false;
                patlamaVar = false;
                oyuncuKonum = sf::Vector2f(0.f, 0.f); 
                dusmanKonum = sf::Vector2f(11 * kare_boyutu, 8 * kare_boyutu);

                int baslangicHaritasi[satir_sayisi][sutun_sayisi] = {
                    {0,0,0,2,2,0,2,0,2,2,0,0,0},
                    {0,1,2,1,2,1,0,1,2,1,2,1,0},
                    {2,2,2,2,0,2,2,2,0,2,2,2,2},
                    {0,1,2,1,2,1,2,1,2,1,2,1,0},
                    {2,0,2,0,2,2,0,2,2,0,2,0,2},
                    {0,1,2,1,2,1,2,1,2,1,2,1,0},
                    {2,2,2,2,0,2,2,2,0,2,2,2,2},
                    {0,1,2,1,2,1,0,1,2,1,2,1,0},
                    {0,0,0,2,2,0,2,0,2,2,0,0,0}
                };

                for (unsigned int i = 0; i < satir_sayisi; i++) {
                    for (unsigned int j = 0; j < sutun_sayisi; j++) {
                        harita[i][j] = baslangicHaritasi[i][j];
                    }
                }
            }
        }
        else
        {
            oyuncu.setColor(sf::Color::White);
        }

        pencere.setTitle("Bomberman | Skor: " + to_string(skor));
        pencere.clear();

        // Harita Çizimi
        for (unsigned int i = 0; i < satir_sayisi; i++)
        {
            for (unsigned int j = 0; j < sutun_sayisi; j++)
            {
                sf::Texture* secilenTexture;
                if (harita[i][j] == KIRILAMAZ_DUVAR) secilenTexture = &duvarTexture;
                else if (harita[i][j] == KIRILABILIR_KUTU) secilenTexture = &kutuTexture;
                else secilenTexture = &zeminTexture;

                sf::Sprite haritaSprite(*secilenTexture);
                sf::Vector2u textureSize = secilenTexture->getSize();

                haritaSprite.setPosition(sf::Vector2f(j * kare_boyutu, i * kare_boyutu));
                haritaSprite.setScale(sf::Vector2f(kare_boyutu / textureSize.x, kare_boyutu / textureSize.y));
                pencere.draw(haritaSprite);
            }
        }

        // Çizimler
        pencere.draw(oyuncu);
        if (dusmanHayatta) pencere.draw(dusman);
        for (const auto& power : poweruplar) pencere.draw(power.sekil);

        if (bombaVar)
        {
            bomba.setPosition(bombaKonum);
            pencere.draw(bomba);
        }

        if (patlamaVar)
        {
            for (const auto& hucre : patlamaHucreleri)
            {
                patlamaSprite.setPosition(sf::Vector2f(hucre.x * kare_boyutu, hucre.y * kare_boyutu));
                pencere.draw(patlamaSprite); // <--- Artık yeni görseli çizecek
            }
        }

        pencere.display();
    }

    return 0;
}