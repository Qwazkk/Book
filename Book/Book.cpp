#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

using namespace std;

class User {
protected:
    string numberPhone;
    string name;
public:
    User(const string& numberPhone, const string& name) {
        this->numberPhone = numberPhone;
        this->name = name;
    }

    void ShowUser() const {
        cout << "Name: " << name << ", Phone: " << numberPhone << endl;
    }

    string GetPhone() const {
        return numberPhone;
    }

    string GetName() const {
        return name;
    }

    string SetName(const string& newname) {
        name = newname;
        return newname;
    }

    string SetPhone(const string& newnumberPhone) {
        numberPhone = newnumberPhone;
        return newnumberPhone;
    }
};

class Spisok {
protected:
    vector<User> users;
    vector<string> spisokZvonkov;
public:
    void AddUser(const string& numberPhone, const string& name) {
        if (numberPhone.size() == 11) {
            users.emplace_back(numberPhone, name);
        }
        else {
            cout << "NEPRAVILNO NABRAN NOMER" << endl;
        }
    }

    void DelUser(const string& name) {
        bool match = false;
        for (auto i = users.begin(); i != users.end(); ++i) {
            if (i->GetName() == name) {
                match = true;
                users.erase(i);
                cout << name << " LIKVIDIROVAN" << endl;
                mciSendString(TEXT("play C:\\Users\\Student\\Downloads\\3900-vot-jeto-ban.mp3 wait"), NULL, 0, NULL);
                break;
            }
        }
        if (!match) {
            cout << "Name not found" << endl;
        }
    }

    void Find(const string& name) {
        bool found = false;
        for (auto& user : users) {
            if (user.GetName() == name) {
                user.ShowUser();
                found = true;
            }
        }
        if (!found) {
            cout << "User not found" << endl;
        }
    }

    void ShowSpisok() const {
        for (const auto& user : users) {
            user.ShowUser();
        }
    }

    void Sort() {
        sort(users.begin(), users.end(),
            [](const User& a, const User& b) {
                return a.GetName() < b.GetName();
            });
    }

    void ReName(const string& name, const string& newname) {
        for (auto& user : users) {
            if (user.GetName() == name) {
                user.SetName(newname);
                break;
            }
        }
    }

    void RePhone(const string& numberPhone, const string& newnumberPhone) {
        for (auto& user : users) {
            if (user.GetPhone() == numberPhone) {
                if (newnumberPhone.size() == 11) {
                    user.SetPhone(newnumberPhone);
                    break;
                }
                else {
                    cout<< "NEPRAVILNO NABRAN NOMER" << endl;
                }
            }
        }
    }

    void Call(const string& name, int choise) {
        bool foundUser = false;
        for (auto& user : users) {
            if (user.GetName() == name) {
                foundUser = true;
                cout << name << " ZVONOK: BLA BLA BLA BLU BLU BLU" << endl;
                spisokZvonkov.push_back(name);
                break;
            }
            if (!foundUser) {
                cout << "TAKOGO NOMERA NETU" << endl;
            }
        }
        if (choise == 1) {
            mciSendString(TEXT("open C:\\Users\\Student\\Downloads\\ZVONOK.mp3 type mpegvideo alias Call1"), NULL, 0, NULL);
            mciSendString(TEXT("play Call1"), NULL, 0, NULL);

            while (true) {
                if (GetAsyncKeyState(VK_SPACE)) {
                    mciSendString(L"stop Call1", NULL, 0, NULL);
                    mciSendString(L"close Music1", NULL, 0, NULL);
                    break;
                }
            }
        }
        if (choise == 2) {
            mciSendString(TEXT("open C:\\Users\\Student\\Downloads\\ZVONOK.mp3 type mpegvideo alias Call1"), NULL, 0, NULL);
            mciSendString(TEXT("play Call1"), NULL, 0, NULL);

            while (true) {
                if (GetAsyncKeyState(VK_SPACE)) {
                    mciSendString(L"stop Call1", NULL, 0, NULL);
                    mciSendString(L"close Music1", NULL, 0, NULL);
                    break;
                }
            }
        }
    }
    void ShowCall() {
        cout << "SPISOK ZVONKOV:" << endl;
        for (auto i = 0; i < spisokZvonkov.size(); ++i) {
            cout << i + 1 << ": " << spisokZvonkov[i] << endl;
        }
    }

    void Music(int choise) {
        if (choise == 1) {
            cout << "Podoshdite, muzikalbnaya pauza!" << endl;
            mciSendString(L"open C:\\Users\\Student\\Downloads\\PESNYA1.mp3 type mpegvideo alias Music1", NULL, 0, NULL);
            mciSendString(L"play Music1", NULL, 0, NULL);

            while (true) {

                if (GetAsyncKeyState(VK_SPACE)) {
                    mciSendString(L"stop Music1", NULL, 0, NULL);
                    mciSendString(L"close Music1", NULL, 0, NULL);
                    break;
                }
            }

        }
        if (choise == 2) {
            cout << "Podoshdite, muzikalbnaya pauza!" << endl;
            mciSendString(L"open C:\\Users\\Student\\Downloads\\PESNYA1.mp3 type mpegvideo alias Music1", NULL, 0, NULL);
            mciSendString(L"play Music1", NULL, 0, NULL);

            while (true) {

                if (GetAsyncKeyState(VK_SPACE)) {
                    mciSendString(L"stop Music1", NULL, 0, NULL);
                    mciSendString(L"close Music1", NULL, 0, NULL);
                    break;
                }
            }

        }
    }
};

int main() {

    Spisok spisok;

    spisok.Music(1);

    spisok.AddUser("79169184852", "Dima");
    spisok.AddUser("72341234121", "Anna");
    spisok.AddUser("71231232134", "Vitya");
    spisok.AddUser("71231232134", "LEXA GARAGE");

    spisok.ShowSpisok();

    spisok.DelUser("LEXA GARAGE");
    //spisok.DelUser("Dima");

    spisok.ShowSpisok();

    spisok.Find("Dima");
    spisok.Find("Anna");

    spisok.Sort();
    spisok.ShowSpisok();

    //spisok.ReName("Dima", "KRUTOY PACIK");
    //spisok.ShowSpisok();

    spisok.RePhone("72341234121", "23132131");
    spisok.ShowSpisok();

    spisok.Call("Dima", 1);
    //spisok.Call("Vitya",2);

    spisok.ShowCall();

    return 0;
}