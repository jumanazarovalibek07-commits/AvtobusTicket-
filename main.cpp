#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

// Matn ko'rinishida kiritilgan qiymatni xavfsiz songa aylantirish
int sonOqish(string xabar) {
    cout << xabar;
    string satr;
    getline(cin,satr);

    // Agar bo'sh qoldirib Enter bosilsa
    if (satr.empty()) {
        throw invalid_argument("Son kiriting!");
    }

    // Har bir belgi raqam ekanligini tekshiramiz (masalan "12a" bo'lsa xato beradi)
    int boshlanish = 0;
    if (satr[0] == '-') boshlanish = 1; // Manfiy son bo'lsa minusni o'tkazamiz

    if (boshlanish == satr.size()) {
        throw invalid_argument("Son kiriting!");
    }

    for (int i = boshlanish; i < satr.size(); i++) {
        if (!isdigit(satr[i])) {
            throw invalid_argument("Son kiriting!");
        }
    }

    return stoi(satr);
}

// Son kerakli oraliqda (masalan 1 dan 10 gacha) ekanligini tekshirish
void oraliqniTekshir(int son, int minSon, int maxSon) {
    if (son < minSon || son > maxSon) {
        throw out_of_range("Son " + to_string(minSon) + " dan " + to_string(maxSon) + " gacha bo'lishi kerak!");
    }
}

// Reyslarni ko'rsatib, foydalanuvchidan reys raqamini olish
int reysTanlash(vector<string>& reyslar) {
    cout << "\nReysni tanlang:" << endl;
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". " << reyslar[i] << endl;
    }

    int reys = sonOqish("Reys raqami (1-3): ");
    oraliqniTekshir(reys, 1, 3);

    return reys - 1; // Foydalanuvchi 1 kiritadi, dasturda u 0-indeks
}

// 1-amal: Joylarni ko'rish
void joylarniKorish(vector<string>& reyslar, vector<vector<string>>& joylar) {
    int r = reysTanlash(reyslar);

    cout << "\n--- " << reyslar[r] << " ---" << endl;
    for (int j = 0; j < 10; j++) {
        if (joylar[r][j] == "") {
            cout << "Joy " << j + 1 << ": bo'sh" << endl;
        } else {
            cout << "Joy " << j + 1 << ": " << joylar[r][j] << endl;
        }
    }
}

// 2-amal: Joy bron qilish
void joyBronQilish(vector<string>& reyslar, vector<vector<string>>& joylar) {
    int r = reysTanlash(reyslar);

    // Avval barcha 10 ta joy band emasligini tekshiramiz
    int bandSoni = 0;
    for (int j = 0; j < 10; j++) {
        if (joylar[r][j] != "") {
            bandSoni++;
        }
    }
    if (bandSoni == 10) {
        throw runtime_error("Barcha joylar band!");
    }

    int joy = sonOqish("Joy raqami (1-10): ");
    oraliqniTekshir(joy, 1, 10);
    int j = joy - 1;

    if (joylar[r][j] != "") {
        throw runtime_error("Bu joy band!");
    }

    cout << "Yo'lovchi ismi: ";
    string ism;
    getline(cin, ism);

    if (ism == "") {
        throw invalid_argument("Ism bo'sh bo'lishi mumkin emas!");
    }

    joylar[r][j] = ism;
    cout << "Joy bron qilindi." << endl;
}

// 3-amal: Bronni bekor qilish
void bronniBekorQilish(vector<string>& reyslar, vector<vector<string>>& joylar) {
    int r = reysTanlash(reyslar);

    int joy = sonOqish("Bekor qilinadigan joy raqami (1-10): ");
    oraliqniTekshir(joy, 1, 10);
    int j = joy - 1;

    if (joylar[r][j] == "") {
        throw runtime_error("Bu joy bron qilinmagan!");
    }

    joylar[r][j] = ""; // Joyni bo'shatamiz
    cout << "Bron bekor qilindi." << endl;
}

int main() {
    vector<string> reyslar = {
        "Toshkent - Samarqand",
        "Toshkent - Buxoro",
        "Toshkent - Andijon"
    };

    // 3 ta reys, har birida 10 tadan bo'sh joy ("")
    vector<vector<string>> joylar(3, vector<string>(10, ""));

    while (true) {
        cout << "\n===============================" << endl;
        cout << "1. Joylarni ko'rish" << endl;
        cout << "2. Joy bron qilish" << endl;
        cout << "3. Bronni bekor qilish" << endl;
        cout << "0. Chiqish" << endl;
        cout << "===============================" << endl;

        try {
            int tanlov = sonOqish("Tanlovni kiriting (0-3): ");

            if (tanlov == 0) {
                cout << "Dastur yakunlandi." << endl;
                break;
            } else if (tanlov == 1) {
                joylarniKorish(reyslar, joylar);
            } else if (tanlov == 2) {
                joyBronQilish(reyslar, joylar);
            } else if (tanlov == 3) {
                bronniBekorQilish(reyslar, joylar);
            } else {
                throw out_of_range("Son 0 dan 3 gacha bo'lishi kerak!");
            }
        } catch (const exception& e) {
            // Har qanday xato shu yerda ushlanadi va dastur to'xtab qolmaydi
            cout << "Xato: " << e.what() << endl;
        }
    }

    return 0;
}
