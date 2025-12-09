#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>

using namespace std;

class TextEditor {
private:
    vector<string> lines;
    string clipboard;
    string currentFile;

public:
    void newFile() {
        lines.clear();
        currentFile = "";
        cout << "Yeni dosya olusturuldu.\n";
    }

    void openFile() {
        cout << "Dosya adi: ";
        cin >> currentFile;

        ifstream file(currentFile);
        if (!file) {
            cout << "Dosya acilamadi!\n";
            return;
        }

        lines.clear();
        string line;
        while (getline(file, line))
            lines.push_back(line);

        file.close();
        cout << "Dosya acildi.\n";
    }

    void saveFile() {
        if (currentFile.empty()) {
            cout << "Kaydedilecek dosya adi: ";
            cin >> currentFile;
        }

        ofstream file(currentFile);
        for (const string& line : lines)
            file << line << "\n";

        file.close();
        cout << "Dosya kaydedildi.\n";
    }

    void writeText() {
        cin.ignore();
        cout << "Metin giriniz (BITIR yaz, cikmak icin):\n";

        string line;
        while (true) {
            getline(cin, line);
            if (line == "BITIR") break;
            lines.push_back(line);
        }
    }

    void printText() {
        cout << "\n----- METIN -----\n";
        for (size_t i = 0; i < lines.size(); i++)
            cout << i + 1 << ": " << lines[i] << endl;
        cout << "-----------------\n";
    }

    void deleteLine() {
        int index;
        cout << "Silinecek satir numarasi: ";
        cin >> index;

        if (index < 1 || index > lines.size()) {
            cout << "Gecersiz satir!\n";
            return;
        }

        lines.erase(lines.begin() + index - 1);
        cout << "Satir silindi.\n";
    }

    void copyLine() {
        int index;
        cout << "Kopyalanacak satir: ";
        cin >> index;

        if (index < 1 || index > lines.size()) {
            cout << "Gecersiz satir!\n";
            return;
        }

        clipboard = lines[index - 1];
        cout << "Kopyalandi.\n";
    }

    void pasteLine() {
        if (clipboard.empty()) {
            cout << "Panoda metin yok.\n";
            return;
        }

        lines.push_back(clipboard);
        cout << "Yapistirildi.\n";
    }

    void searchText() {
        cin.ignore();
        cout << "Aranacak kelime / regex: ";
        string pattern;
        getline(cin, pattern);

        regex reg(pattern);
        bool found = false;

        for (size_t i = 0; i < lines.size(); i++) {
            if (regex_search(lines[i], reg)) {
                cout << "Bulundu (" << i + 1 << "): " << lines[i] << endl;
                found = true;
            }
        }

        if (!found)
            cout << "Metin bulunamadi.\n";
    }

    void menu() {
        cout << "\n--- TEXT EDITOR ---\n";
        cout << "1. Yeni Dosya\n";
        cout << "2. Dosya Ac\n";
        cout << "3. Kaydet\n";
        cout << "4. Metin Yaz\n";
        cout << "5. Yazdir\n";
        cout << "6. Satir Sil\n";
        cout << "7. Satir Kopyala\n";
        cout << "8. Yapistir\n";
        cout << "9. Ara (Regex)\n";
        cout << "0. Cikis\n";
    }
};

int main() {
    TextEditor editor;
    int choice;

    do {
        editor.menu();
        cout << "Secim: ";
        cin >> choice;

        switch (choice) {
        case 1: editor.newFile(); break;
        case 2: editor.openFile(); break;
        case 3: editor.saveFile(); break;
        case 4: editor.writeText(); break;
        case 5: editor.printText(); break;
        case 6: editor.deleteLine(); break;
        case 7: editor.copyLine(); break;
        case 8: editor.pasteLine(); break;
        case 9: editor.searchText(); break;
        case 0: cout << "Cikis yapiliyor...\n"; break;
        default: cout << "Gecersiz secim!\n";
        }
    } while (choice != 0);

    return 0;
}
