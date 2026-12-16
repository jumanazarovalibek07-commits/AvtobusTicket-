#include <iostream>
#include <string>

using namespace std;

int main() {
    // Saytdagi yo'nalishlar va narxlar
    string reyslar[3] = {
        "Toshkent -> Samarqand (08:00)",
        "Toshkent -> Buxoro (12:30)",
        "Toshkent -> Xiva (18:00)"
    };
    int narxlar[3] = {115000, 155000, 220000};

    // Avtobus saloni (3 ta reys, har birida 51 ta o'rindiq)
    string joylar[3][51];
    string telefonlar[3][51];

    // Boshqa yo'lovchilar oldindan band qilgan joylar ("BAND" deb belgilangan)
    joylar[0][2] = "BAND";
    joylar[0][3] = "BAND";

    int tanlov;
    while (true) {
        cout << "\n=== AVTOBUSTICKET - SAYOHATNI BOSHLANG ===\n";
        cout << "1. Mavjud reyslarni ko'rish\n";
        cout << "2. Avtobus salonidan joy band qilish (51 o'rindiq)\n";
        cout << "3. Mening chiptalarim\n";
        cout << "0. Chiqish\n";
        cout << "Tanlov: ";
        cin >> tanlov;

        // Harf kiritilganda dastur to'xtab qolmasligi uchun himoya
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Xato: Faqat raqam kiriting!\n";
            continue;
        }

        if (tanlov == 0) {
            cout << "Oq yo'l! Dastur yakunlandi.\n";
            break;
        }
        // 1-BO'LIM: Reyslarni ko'rish
        else if (tanlov == 1) {
            cout << "\n--- Mavjud reyslar (2+2 Standart, 51 o'rindiq) ---\n";
            for (int i = 0; i < 3; i++) {
                cout << i + 1 << ". " << reyslar[i]
                     << " | Narxi: " << narxlar[i] << " so'm\n";
            }
        }
        // 2-BO'LIM: Joy band qilish
        else if (tanlov == 2) {
            int r, joy;
            cout << "\nReysni tanlang (1-3): ";
            cin >> r;
            if (cin.fail() || r < 1 || r > 3) {
                cin.clear(); cin.ignore(1000, '\n');
                cout << "Xato reys tanlandi!\n";
                continue;
            }

            // 51 ta o'rindiqni ekranga chiqarish
            cout << "\n--- Avtobus saloni ([X] - band) ---\n";
            for (int j = 0; j < 51; j++) {
                if (joylar[r - 1][j] == "") cout << "[" << j + 1 << "] ";
                else cout << "[X] ";

                if ((j + 1) % 4 == 0) cout << "\n";
            }

            cout << "\nO'rindiq raqamini tanlang (1-51): ";
            cin >> joy;
            if (cin.fail() || joy < 1 || joy > 51 || joylar[r - 1][joy - 1] != "") {
                cin.clear(); cin.ignore(1000, '\n');
                cout << "Bu joy band yoki noto'g'ri raqam kiritildi!\n";
                continue;
            }

            cin.ignore();
            cout << "Yo'lovchi ism-familiyasi: ";
            getline(cin, joylar[r - 1][joy - 1]);

            cout << "Telefon raqami (+998...): ";
            getline(cin, telefonlar[r - 1][joy - 1]);

            cout << "\n>>> Chipta muvaffaqiyatli band qilindi! <<<\n";
        }
        // 3-BO'LIM: Faqat o'zingiz sotib olgan chiptalar
        else if (tanlov == 3) {
            bool topildi = false;
            cout << "\n--- Mening chiptalarim ---\n";
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 51; j++) {
                    // Bo'sh bo'lmagan va "BAND" bo'lmagan (ya'ni siz olgan) chiptalar
                    if (joylar[i][j] != "" && joylar[i][j] != "BAND") {
                        cout << "Reys: " << reyslar[i]
                             << " | Joy: #" << j + 1
                             << " | Yo'lovchi: " << joylar[i][j]
                             << " | Tel: " << telefonlar[i][j]
                             << " | To'lov: " << narxlar[i] << " so'm\n";
                        topildi = true;
                    }
                }
            }
            if (!topildi) cout << "Hozircha chiptalar yo'q.\n";
        }
        else {
            cout << "Noto'g'ri buyruq! 0 dan 3 gacha raqam kiriting.\n";
        }
    }
    return 0;
}
//Yakuniy versiya
