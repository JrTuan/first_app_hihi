#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

//lưu trữ dữ liệu thẻ
class Flashcard {
public:
    string word;
    string meaning;
    Flashcard(string w, string m) : word(w), meaning(m) {}
};

//quản lý giao diện và ngôn ngữ
class InterfaceManager {
public:
    string inputSize, enterPair, wordLabel, meaningLabel, startStudy, correct, wrong, 
           summaryTitle, result, retryPrompt, studyAgainPrompt, goodbye, error, pressAny;

    void setLanguage(string choice) {
        if (choice == "2") {
            summaryTitle = "BANG DIEM";
            inputSize = "Nhap so luong tu muon hoc: ";
            enterPair = "Cap tu thu ";
            wordLabel = "Tu: ";
            meaningLabel = "Nghia: ";
            startStudy = "He thong da ghi nho. Bat dau!";
            correct = "Chinh xac!";
            wrong = "Chua dung! Dap an chinh xac la: ";
            result = "Ket qua";
            retryPrompt = "Ban co muon hoc tiep? y(dong y)/n(khong): ";
            studyAgainPrompt = "Ban co muon hoc lai khong? y(dong y)/n(khong): ";
            goodbye = "Tam biet nguoi ban cham chi! Nhan x2 Enter ky de thoat.";
            error = "toi buon....";
            pressAny = "Nhap bat ky: ";
        } else {
            summaryTitle = "SCORE BOARD";
            inputSize = "Enter number of words: ";
            enterPair = "Pair number ";
            wordLabel = "Word: ";
            meaningLabel = "Meaning: ";
            startStudy = "System memorized. Start!";
            correct = "Correct!";
            wrong = "Not correct! The answer: ";
            result = "Result";
            retryPrompt = "Do you want to continue? y(yes)/n(no): ";
            studyAgainPrompt = "Do you want to study again? y(yes)/n(no): ";
            goodbye = "Goodbye good friend! Press x2 Enter to quit.";
            error = "im sad....";
            pressAny = "Press any key: ";
        }
    }
};

//control
class FlashcardApp {
private:
    vector<Flashcard> deck;
    InterfaceManager ui;
    
    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    bool isYes(string s) {
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s == "y";
    }

    bool isNo(string s) {
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s == "n";
    }

    void showSummary(int score, int total) {
        clearScreen();
        double ratio = (double)score / total;
        cout << "========= " << ui.summaryTitle << " =========" << endl;
        cout << ui.result << ": " << score << "/" << total << endl;

        if (ui.summaryTitle == "BANG TONG KET") {
            if (ratio == 1.0) cout << "Chuc mung! ban thuc su la mot thien tai!" << endl;
            else if (ratio >= 0.66) cout << "Ban da lam rat tot, gan nhu hoan hao." << endl;
            else if (ratio >= 0.33) cout << "Co gang hon chut nua, ban dang di dung huong." << endl;
            else cout << "Dung bo cuoc, kien tri se dan den thanh cong." << endl;
        } else {
            if (ratio == 1.0) cout << "Congratulations! you are a genius!" << endl;
            else if (ratio >= 0.66) cout << "Well done! You've almost mastered it." << endl;
            else if (ratio >= 0.33) cout << "Keep it up! You are on the right track." << endl;
            else cout << "Don't give up! Persistence is the key to success." << endl;
        }
    }

public:
    void run() {
        while (true) {
            clearScreen();
            cout << "--- CHON NGON NGU (LANGUAGE SELECTION) ---" << endl;
            cout << "1. English (default)" << endl;
            cout << "2. Tieng Viet" << endl;
            cout << "3. Tieng Mars" << endl;
            cout << "Chon (choose) (1-3): ";
            
            string langChoice;
            getline(cin, langChoice);

            if (langChoice == "3") {
                cout << "\nkhong co du lieu (no data, for fun only)\n nhan Enter de tro ve (press Enter to get back): ";
                string d; getline(cin, d); continue;
            }

            ui.setLanguage(langChoice);
            if (langChoice != "1" && langChoice != "2") {
                cout << "\nInvalid choice! Defaulting to English..." << endl;
                #ifdef _WIN32
                    system("pause");
                #endif
            }

            clearScreen();
            int numWords;
            cout << ui.inputSize;
            while (!(cin >> numWords) || numWords <= 0) {
                cout << "Error! Invalid number: ";
                cin.clear(); cin.ignore(1000, '\n');
            }
            cin.ignore(1000, '\n');

            deck.clear();
            for (int i = 0; i < numWords; ++i) {
                string w, m;
                cout << ui.enterPair << i + 1 << ":" << endl;
                cout << ui.wordLabel; getline(cin, w);
                cout << ui.meaningLabel; getline(cin, m);
                deck.emplace_back(w, m);
            }

            bool studyAgain = true;
            while (studyAgain) {
                clearScreen();
                cout << ui.startStudy << " (" << deck.size() << ")" << endl;
                int score = 0;
                vector<Flashcard> currentDeck = deck;
                shuffle(currentDeck.begin(), currentDeck.end(), default_random_engine(time(0)));

                for (const auto& card : currentDeck) {
                    string ans;
                    cout << "\n" << ui.wordLabel << card.word << " -> ? ";
                    getline(cin, ans);
                    if (ans == card.meaning) { cout << ui.correct << endl; score++; }
                    else { cout << ui.wrong << card.meaning << endl; }
                }

                showSummary(score, deck.size());

                int fails = 0;
                while (true) {
                    string c1, c2;
                    cout << "\n" << ui.retryPrompt; getline(cin, c1);
                    if (isNo(c1)) {
                        cout << ui.goodbye << endl;
                        string ex; getline(cin, ex); return;
                    } else if (isYes(c1)) {
                        bool innerBreak = false;
                        while (true) {
                            cout << ui.studyAgainPrompt; getline(cin, c2);
                            if (isYes(c2)) { studyAgain = true; innerBreak = true; break; }
                            else if (isNo(c2)) { studyAgain = false; innerBreak = true; break; }
                            else { 
                                if (++fails >= 3) goto error_handler; 
                                cout << "y/n?" << endl; 
                            }
                        }
                        if (innerBreak) break;
                    } else { 
                        if (++fails >= 3) goto error_handler; 
                        cout << "y/n?" << endl; 
                    }
                }
                continue;

                error_handler:
                    cout << "\n" << ui.error << endl;
                    cout << ui.pressAny; string d; getline(cin, d);
                    studyAgain = false;
            }
        }
    }
};

int main() {
    FlashcardApp app;
    app.run();
    return 0;
}