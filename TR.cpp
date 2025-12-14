#include <iostream>
#include <fstream>
#include<string>
#include<Windows.h>
#include<conio.h>

using namespace std;

void e() {
    cout << "loading";
    for (int i = 0; i < 5; i++) {
        Sleep(300);
        cout << ".";
    }
    cout << endl;
}

struct fard {
    string jensiat;
    string name;
    string famil;
    string telefon;
    string telefonmadar;
    string telefonpedar;
    fard* next;
};





fard* first = nullptr;



void setcollor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

int menu() {
    const string items[] = {
        " addfard",
        " serch fard",
        "sort list",
        "view list",
        "exsit"
    };

    int n = sizeof(items) / sizeof(items[0]);
    int selected = 0;

    while (true) {
        system("cls");
        cout << "===========  daftarch telefon ===========\n\n";
        for (int i = 0; i < n; ++i) {
            if (i == selected) {
                setcollor(10);
                cout << " > " << items[i] << endl;
                setcollor(7);
            }
            else {
                cout << "   " << items[i] << endl;
            }
        }

        int ch = _getch();
        if (ch == 224) {
            ch = _getch();
            if (ch == 72) {
                selected = (selected - 1 + n) % n;
            }
            else if (ch == 80) {
                selected = (selected + 1) % n;
            }
        }
        else if (ch == 13) {
            return selected + 1;
        }
    }
}




int menus( fard*r) {
    const string items[] = {


        " remove",
        " edit",
        "show famili",
        "view fard",
        "exsit"
    };

    int n = sizeof(items) / sizeof(items[0]);
    int selected = 0;

    while (true) {
        system("cls");
        cout << "===========  daftarch telefon ===========\n\n";
        cout << r->name<<" "<<r->famil<<" ("<<r->telefon<<")"<<endl;
        fard* p = nullptr;
        fard* m = nullptr;
       fard* temp = first;
       while (temp != nullptr)
       {
           if (r->telefonmadar == temp->telefon) {
               m = temp;
           }
           if (r->telefonpedar == temp->telefon) {
               p = temp;
           }
           temp = temp->next;
        }


       if (m) {
           cout << "madar:\t" << m->name << " " << m->famil<<" ("<<m->telefon<<")"<<endl;
       }
       
       if (p) {
           cout << "pedar:\t" << p->name << " " << p->famil<<" ("<<p->telefon<<")" << endl;
          
       }
       cout << endl;
        
        for (int i = 0; i < n; ++i) {
            if (i == selected) {
                setcollor(10);
                cout << " > " << items[i] << endl;
                setcollor(7);
            }
            else {
                cout << "   " << items[i] << endl;
            }
        }

        int ch = _getch();
        if (ch == 224) {
            ch = _getch();
            if (ch == 72) {
                selected = (selected - 1 + n) % n;
            }
            else if (ch == 80) {
                selected = (selected + 1) % n;
            }
        }
        else if (ch == 13) {
            return selected + 1;
        }
    }
}


int ed() {
    const string items[] = {
           " jensyat",
           "name ",
           "famil",
           "telefon",
           "telefon madar",
           "telefon pedar",
           " exist"

    };

    int n = sizeof(items) / sizeof(items[0]);
    int selected = 0;

    while (true) {
        system("cls");
        cout << "===========  edit ===========\n\n";
        for (int i = 0; i < n; ++i) {
            if (i == selected) {
                setcollor(10);
                cout << " > " << items[i] << endl;
                setcollor(7);
            }
            else {
                cout << "   " << items[i] << endl;
            }
        }

        int ch = _getch();
        if (ch == 224) {
            ch = _getch();
            if (ch == 72) {
                selected = (selected - 1 + n) % n;
            }
            else if (ch == 80) {
                selected = (selected + 1) % n;
            }
        }
        else if (ch == 13) {
            return selected + 1;
        }
    }
}





bool chekt(string p) {
    // bool b = true;
    if (p == "-") {
        return true;
    }
    else if (p.size() != 11) {

        return false;


    }
    for (int i = 0; i <= 10; i++) {

        if (!isdigit(p[i]))
            return false;

    }

    if (p.substr(0, 2) != "09") {
        return false;
    }
    return true;
}

bool chekj(string l) {
    // bool n = true;
    if (l == "f" or l == "m") {
        return true;
    }
    return false;
}






void addfard(string j, string n, string f, string t, string tm, string tp) {
    fard* newnode = new fard();

    newnode->jensiat = j;
    newnode->name = n;
    newnode->famil = f;
    newnode->telefon = t;
    newnode->telefonmadar = tm;
    newnode->telefonpedar = tp;
    newnode->next = nullptr;

    if (first == nullptr) {
        first = newnode;
        return;
    }

    fard* temp = first;
    while (temp->next != nullptr) {
        temp = temp->next;

    }
    temp->next = newnode;
}


void readfile() {
    first = nullptr;
    ifstream file("C:/Users/IT ZOOM/Desktop/New folder/ telefon.txt");
    if (!file) {
        cout << " no fail";
        return;
    }

    string j, n, f, t, tm, tp, line;
    while (getline(file, line)) {
        int sp1 = line.find(" ");
        int sp2 = line.find(" ", sp1 + 1);
        int sp3 = line.find(" ", sp2 + 1);
        int sp4 = line.find(" ", sp3 + 1);
        int sp5 = line.find(" ", sp4 + 1);

        j = line.substr(0, sp1);
        n = line.substr(sp1 + 1, sp2 - sp1 - 1);
        f = line.substr(sp2 + 1, sp3 - sp2 - 1);
        t = line.substr(sp3 + 1, sp4 - sp3 - 1);
        tm = line.substr(sp4 + 1, sp5 - sp4 - 1);
        tp = line.substr(sp5 + 1);

        addfard(j, n, f, t, tm, tp);
    }

    file.close();
}

void sevefile() {
    ofstream file("C:/Users/IT ZOOM/Desktop/New folder/ telefon.txt");
    if (!file) {
        cout << " no fail";
        return;


    }
    fard* temp = first;

    while (temp != nullptr) {
        file << temp->jensiat << " " << temp->name << " " << temp->famil << " " << temp->telefon << " " << temp->telefonmadar << " " << temp->telefonpedar << endl;
        temp = temp->next;
    }
    file.close();
}

void addfardtolist() {

    //    readfile();
     //   bool p=true;

    string jensiat, name, famil, telefon, telefonmadar, telefonpedar;
    do {
        setcollor(11);
        cout << "jensiat (m or f) ==";
        cin >> jensiat;
        if (!chekj(jensiat))
            cout << " jensiat na motabar\n";
        //     p = false;
    } while (!chekj(jensiat));
    setcollor(14);

    cout << "name==";
    cin >> name;
    cout << " famil==";
    cin >> famil;

    do {
        setcollor(6);
        cout << "telefon==";
        cin >> telefon;
        if (!chekt(telefon)) {
            cout << " not motabar\n";
        }
    } while (!chekt(telefon));
    do {
        setcollor(10);
        cout << "telefon madar== ";
        cin >> telefonmadar;
        if (!chekt(telefonmadar)) {
            cout << " not motabar\n";
        }
    } while (!chekt(telefonmadar));

    do {
        setcollor(13);
        cout << "telefon pedar==";
        cin >> telefonpedar;


        if (!chekt(telefonpedar)) {
            cout << " not motabar\n";
        }
    } while (!chekt(telefonpedar));






    ifstream file("C:/Users/IT ZOOM/Desktop/New folder/ telefon.txt");
    if (!file) {
        cout << " no fail";
        return;
    }
    bool g = true;
    string j, n, f, t, tm, tp, line;
    while (getline(file, line)) {
        int sp1 = line.find(" ");
        int sp2 = line.find(" ", sp1 + 1);
        int sp3 = line.find(" ", sp2 + 1);
        int sp4 = line.find(" ", sp3 + 1);
        int sp5 = line.find(" ", sp4 + 1);

        j = line.substr(0, sp1);
        n = line.substr(sp1 + 1, sp2 - sp1 - 1);
        f = line.substr(sp2 + 1, sp3 - sp2 - 1);
        t = line.substr(sp3 + 1, sp4 - sp3 - 1);
        tm = line.substr(sp4 + 1, sp5 - sp4 - 1);
        tp = line.substr(sp5 + 1);

        if (telefon == t) {
            g = false;

        }
    }

    file.close();


    if (!g) {
        cout << " fard added gabl\n";
        system("pause");
        return;
    }
    else

        addfard(jensiat, name, famil, telefon, telefonmadar, telefonpedar);
    sevefile();

    cout << "added\n";
    system("pause");
}


void viewlist() {
    ifstream file("C:/Users/IT ZOOM/Desktop/New folder/ telefon.txt");
    if (!file) {
        cout << " no fail";
        return;
    }
    int i = 1;
    fard* temp;
    temp = first;
    while(temp!=nullptr ){
        if (temp->jensiat == "m")
            setcollor(9);
        else setcollor(13);
        cout << i << "--" << temp->name << " " << temp->famil << " " << temp->telefon << endl;
        i++;
        temp = temp->next;
    }
    setcollor(7);
    system("pause");
}


void view(fard* n) {

    cout << "\n ======etelaat======\n";
    setcollor(6);
    cout << " jensiat:  " << n->jensiat << endl;
    cout << " name:  " << n->name << endl;
    cout << " famil:  " << n->famil << endl;
    cout << " telefon fard:  " << n->telefon << endl;
    cout << " telefon madar:  " << n->telefonmadar << endl;
    cout << " telefon pedar:  " << n->telefonpedar << endl;



}


void edit(fard* n) {
    int c;

    while (true) {
        system("cls");
      //  cout << " kodam bakhsh\n";
        //cout << "1-jensiat\n2-name\n3-famil\n4-telefon fard\n5-telefon madar\n6-telefon pedar\n 7-exist\n";
        //cin >> c;
        int c;
        c = ed();
        if (c == 1) {
            setcollor(9);

            cout << "new jensiat\n";
            cin >> n->jensiat;



        }
        if (c == 2) {
            cout << "new name\n";
            cin >> n->name;

        }
        if (c == 3) {
            cout << "new famil\n";
            cin >> n->famil;

        }

        if (c == 4) {
            cout << "new telefon fard\n";
            cin >> n->telefon;


        }
        if (c == 5) {
            cout << "new telefon madar\n";
            cin >> n->telefonmadar;

        }
        if (c == 6) {
            cout << "new telefon pedar\n";
            cin >> n->telefonpedar;

        }
        if (c == 7)
        {

            cout << " exist";
            system("pause");
            break;
        }
        sevefile();
        cout << " ba movafaghiat anjam shod\n";
        system("pause");
    }
    _getch();
}


void remove(fard* node) {
    if (first == nullptr) {
        return;
    }

    if (first == node) {
        first = first->next;
        delete node;
        sevefile();
        cout << "remove";
    }

    fard* temp = first;
    while (temp->next != nullptr) {
        if (temp->next == node) {
            temp->next = node->next;
            delete node;
            sevefile();
            cout << "remove";
        }
        temp = temp->next;
    }


}

void showfamili(fard* n) {
    cout << " ==========famili for" << " " << n->name << " " << n->famil << " ============" << endl;



    fard* temp;
    //  cout << " test" << endl;

    fard* pedar = nullptr;
    fard* madar = nullptr;


    temp = first;
    while (temp != nullptr) {

        if (temp->telefon == n->telefonpedar) {
            pedar = temp;

        }
        if (temp->telefon == n->telefonmadar) {
            madar = temp;
        }
        temp = temp->next;
    }
    if (pedar) {
        setcollor(14);
        cout << " pedar=" << pedar->name << " " << pedar->famil << endl;
    }
    if (madar) {
        cout << " madar=" << madar->name << " " << madar->famil << endl;
    }



    fard* gpp = nullptr;
    fard* gmp = nullptr;

    temp = first;
    if (pedar) {

        while (temp != nullptr) {
            setcollor(12);

            if (temp->telefon == pedar->telefonpedar)
                gpp = temp;
            if (temp->telefon == pedar->telefonmadar)
                gmp = temp;
            temp = temp->next;
        }
        if (gpp) {
            cout << " pedar bozarg pedar=" << gpp->name << " " << gpp->famil << endl;
        }
        if (gmp) {
            cout << " madar bozarg pedar=" << gmp->name << " " << gmp->famil << endl;
        }

    }



    fard* gpm = nullptr;
    fard* gmm = nullptr;

    if (madar) {



        temp = first;


        while (temp != nullptr) {


            if (temp->telefon == madar->telefonpedar and temp->telefon != "-") {
                gpm = temp;
            }
            if (temp->telefon == madar->telefonmadar and temp->telefon != "-") {
                gmm = temp;
            }
            temp = temp->next;
        }
        if (gpm) {
            cout << " pedar bozarg madar=" << gpm->name << " " << gpm->famil << endl;
        }
        if (gmm) {
            cout << " madar bozarg madar=" << gmm->name << " " << gmm->famil << endl;
        }
    }
    //   cout << " test" << endl;

   /* fard* ppp = nullptr;

    fard* p2 = nullptr;
    fard* p3 = nullptr;
    fard* p4 = nullptr;
    while (temp != nullptr) {
        if (temp->telefon == gpp->telefonpedar) {
            ppp = temp;
            cout << " pedar1=" << temp->name << " " << temp->famil << endl;
            if (ppp) {
                while (temp != nullptr) {
                    temp = first;
                    if (ppp->telefonpedar == temp->telefon) {
                        p2 = temp;
                        cout << " p2" << temp->name << endl;
                    }
                    temp = temp->next;
                }
                if (p2) {
                    while (temp != nullptr) {
                        temp = first;
                        if (temp->telefon == p2->telefonpedar) {
                            p3 = temp;
                            cout << " p3" << temp->name;
                        }
                        temp = temp->next;
                    }
                    if (p3) {
                        while (temp != nullptr) {

                            temp = first;
                            if (temp->telefon == p3->telefonpedar) {
                                p4 = temp;
                                cout << " p4" << temp->name << endl;
                            }
                            temp = temp->next;
                        }
                    }
                }
            }
        }*/


        temp = first;


        fard* bt = nullptr;
        fard* kt = nullptr;
        fard* bn = nullptr;
        fard* kn = nullptr;

        temp = first;

        while (temp != nullptr) {


            if (n != temp and temp->telefonmadar == n->telefonmadar and temp->telefonpedar == n->telefonpedar and n->telefonmadar != "-") {
                setcollor(1);
                //cout << " hastan"<<endl;

                if (temp->jensiat == "m") {

                    bt = temp;

                    cout << " baradar tani=" << temp->name << " " << temp->famil << endl;
                }
            }


            if (temp != n and temp->telefonmadar == n->telefonmadar and temp->telefonpedar == n->telefonpedar and n->telefonmadar != "-") {
                if (temp->jensiat == "f") {
                    kt = temp;
                    cout << " khahar tani=" << temp->name << " " << temp->famil << endl;
                }
            }
            if (temp->telefonmadar == n->telefonmadar and temp->telefonpedar != n->telefonpedar or temp->telefonmadar != n->telefonmadar and temp->telefonpedar == n->telefonpedar and temp->telefonmadar != "-" and temp->telefonpedar != "-") {
                if (temp->jensiat == "m") {
                    bn = temp;
                    cout << " baradar natani=" << temp->name << " " << temp->famil << endl;
                }
            }
            if (temp->telefonmadar == n->telefonmadar and temp->telefonpedar != n->telefonpedar or temp->telefonmadar != n->telefonmadar and temp->telefonpedar == n->telefonpedar and n->telefonmadar != "-" and n->telefonpedar != "-") {
                if (temp->jensiat == "f") {
                    kn = temp;
                    cout << "khahar natani=" << temp->name << " " << temp->famil << endl;
                }



            }

            temp = temp->next;
        }






        fard* at = nullptr;
        fard* amot = nullptr;
        fard* an = nullptr;
        fard* amon = nullptr;
        if (pedar) {

            temp = first;
            while (temp != nullptr) {
                setcollor(8);

                if (temp->telefon != pedar->telefon and temp->telefonmadar == pedar->telefonmadar and temp->telefonpedar == pedar->telefonpedar and pedar->telefonpedar != "-") {
                    if (temp->jensiat == "m") {
                        amot = temp;

                        cout << "amo tani==" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonmadar == pedar->telefonmadar and temp->telefonpedar == pedar->telefonpedar and pedar->telefonpedar != "-") {
                    if (temp->jensiat == "f") {
                        at = temp;
                        cout << " ame tani=" << temp->name << " " << temp->famil << endl;

                    }
                }
                if (temp->telefonmadar == pedar->telefonmadar and temp->telefonpedar != pedar->telefonpedar or temp->telefonmadar != pedar->telefonmadar and temp->telefonpedar == pedar->telefonpedar and pedar->telefonpedar != "-") {
                    if (temp->jensiat == "m") {
                        amon = temp;
                        cout << " amo natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonmadar == pedar->telefonmadar and temp->telefonpedar != pedar->telefonpedar or temp->telefonmadar != pedar->telefonmadar and temp->telefonpedar == pedar->telefonpedar and pedar->telefonpedar != "-") {
                    if (temp->jensiat == "f") {
                        an = temp;
                        cout << " ame natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                temp = temp->next;
            }
        }






        fard* daeit = nullptr;
        fard* khalet = nullptr;
        fard* daein = nullptr;
        fard* khalen = nullptr;
        if (madar) {

            temp = first;
            while (temp != nullptr) {
                setcollor(10);
                if (temp->telefonmadar == madar->telefonmadar and temp->telefonpedar == madar->telefonpedar and madar->telefonmadar != "-" and madar->telefonpedar != "-" and madar->telefonmadar != "-") {

                    if (temp->jensiat == "m") {
                        daeit = temp;
                        cout << " daei tani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefon != madar->telefon and temp->telefonmadar == madar->telefonmadar and temp->telefonpedar == madar->telefonpedar and madar->telefonmadar != "-" and madar->telefonpedar != "-") {


                    if (temp->jensiat == "f") {
                        khalet = temp;
                        cout << " khale tani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonmadar == madar->telefonmadar and temp->telefonpedar != madar->telefonpedar or temp->telefonmadar != madar->telefonmadar and temp->telefonpedar == madar->telefonpedar) {
                    if (temp->jensiat == "m") {
                        daein = temp;
                        cout << " daei natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefon != madar->telefon and temp->telefonmadar == madar->telefonmadar and temp->telefonpedar != madar->telefonpedar or temp->telefonmadar != madar->telefonmadar and temp->telefonpedar == madar->telefonpedar) {
                    if (temp->jensiat == "f") {
                        khalen = temp;
                        cout << " khale natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                temp = temp->next;
            }


        }
        fard* pesaramo = nullptr;
        fard* dokhtaramo = nullptr;
        fard* pesaramonatani = nullptr;
        fard* dokhtaramonatani = nullptr;
        if (amot or amon) {
            temp = first;

            while (temp != nullptr) {
                setcollor(13);
                if (temp->telefonpedar == amot->telefon) {
                    if (temp->jensiat == "m") {
                        pesaramo = temp;
                        cout << "pesar amo=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonpedar == amot->telefon) {
                    if (temp->jensiat == "f") {
                        dokhtaramo = temp;
                        cout << "dokhtar amo=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonpedar == amon->telefon) {
                    if (temp->jensiat == "m") {
                        pesaramo = temp;
                        cout << "pesar amo natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonpedar == amon->telefon) {
                    if (temp->jensiat == "f") {
                        pesaramo = temp;
                        cout << "dokhtar amo natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                /* if (damo)
                     cout << "dokhtar amo=" << damo->name << " " << damo->name << endl;
                 if (pamo)
                     cout << " pesar amo=" << pamo->name << " " << pamo->famil << endl;*/
                temp = temp->next;
            }

        }

        if (at) {

            fard* pa = nullptr;
            fard* da = nullptr; \

                temp = first;

            while (temp != nullptr) {
                setcollor(11);

                if (temp->telefonmadar == at->telefon) {
                    if (temp->jensiat == "m") {
                        pa = temp;
                        cout << " pesar ame=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonmadar == at->telefon) {
                    if (temp->jensiat == "f") {
                        da = temp;
                        cout << "dokhtar ame=" << temp->name << " " << temp->famil << endl;
                    }
                }
                /*  if (da)
                      cout << "dokhtar ame=" << da->name << " " << da->name << endl;
                  if (pa)
                      cout << " pesar ame=" << pa->name << " " << pa->famil << endl;*/
                temp = temp->next;

            }
        }
        if (an) {

            fard* pan = nullptr;
            fard* dan = nullptr;

            temp = first;


            while (temp != nullptr) {

                if (temp->telefonmadar == an->telefon) {
                    if (temp->jensiat == "m") {
                        pan = temp;
                        cout << " pesar ame natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonpedar == an->telefon) {
                    if (temp->jensiat == "f") {
                        dan = temp;
                        cout << "dokhtar ame natani=" << temp->name << " " << temp->name << endl;
                    }
                }
                /*   if (dan)
                       cout << "dokhtar ame natani=" << dan->name << " " << dan->name << endl;
                   if (pan)
                       cout << " pesar ame natani=" << pan->name << " " << pan->famil << endl;*/
                temp = temp->next;


            }
        }
        if (daeit) {

            fard* pd = nullptr;
            fard* dd = nullptr;

            temp = first;

            while (temp != nullptr) {
                setcollor(9);

                if (temp->telefonpedar == daeit->telefon) {
                    if (temp->jensiat == "m") {
                        pd = temp;
                        cout << " pesar daei=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonpedar == daeit->telefon) {
                    if (temp->jensiat == "f") {
                        dd = temp;
                        cout << "dokhtar daei=" << temp->name << " " << temp->famil << endl;
                    }
                }
                /*   if (dd)
                       cout << "dokhtar daei=" << dd->name << " " << dd->name << endl;
                   if (pd)
                       cout << " pesar daei=" << pd->name << " " << pd->famil << endl;*/
                temp = temp->next;

            }
        }

        if (daein) {

            fard* pdn = nullptr;
            fard* ddn = nullptr;

            temp = first;
            while (temp != nullptr) {

                if (temp->telefonpedar == daein->telefon) {
                    if (temp->jensiat == "m") {
                        pdn = temp;
                        cout << " pesar daei natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonpedar == daein->telefon) {
                    if (temp->jensiat == "f") {
                        ddn = temp;
                        cout << "dokhtar daei natani=" << temp->name << " " << temp->famil << endl;
                    }
                }
                /*  if (ddn)
                      cout << "dokhtar daei natani=" << ddn->name << " " << ddn->name << endl;
                  if (pdn)
                      cout << " pesar daei natani=" << pdn->name << " " << pdn->famil << endl;*/
                temp = temp->next;

            }
        }

        if (khalet) {

            fard* pk = nullptr;
            fard* dkh = nullptr;
            temp = first;

            while (temp != nullptr) {

                if (temp->telefonmadar == khalet->telefon) {
                    if (temp->jensiat == "m") {

                        pk = temp;
                        cout << " pesar khale=" << temp->name << " " << temp->famil << endl;
                    }
                }
                if (temp->telefonmadar == khalet->telefon) {
                    if (temp->jensiat == "f") {
                        dkh = temp;

                        cout << "dokhtar khale=" << temp->name << " " << temp->famil << endl;
                    }
                }

                temp = temp->next;

            }
        }

        if (khalen) {

            fard* pkn = nullptr;
            fard* dkhn = nullptr;

            temp = first;
            while (temp != nullptr) {

                if (temp->telefonmadar == khalen->telefon) {
                    if (temp->jensiat == "m") {
                        pkn = temp;

                        cout << " pesar khale natani=" << temp->name << " " << temp->famil << endl;
                        /*  setcollor()
                          cout << " " << temp->telefon << endl;*/
                    }
                }
                if (temp->telefonmadar == khalen->telefon) {
                    if (temp->jensiat == "f") {
                        dkhn = temp;
                        cout << "dokhtar khale natani=" << temp->name << " " << temp->name << endl;
                    }
                }
                /*  if (dkhn)
                      cout << "dokhtar khale natani=" << dkhn->name << " " << dkhn->name << endl;
                  if (pkn)
                      cout << " pesar khale natani=" << pkn->name << " " << pkn->famil << endl;*/
                temp = temp->next;
            }
        }



        fard* pesar = nullptr;
        fard* dokhtar = nullptr;

        temp = first;

        while (temp != nullptr) {
            setcollor(5);
            if (temp->telefonpedar == n->telefon || temp->telefonmadar == n->telefon) {
                if (temp->jensiat == "m") {
                    pesar = temp;
                    cout << "pesar=" << temp->name << " " << temp->famil << endl;

                }
                if (temp->jensiat == "f") {
                    dokhtar = temp;
                    cout << "dokhtar=" << temp->name << " " << temp->famil << endl;
                }
            }
            temp = temp->next;
        }


        fard* navehp = nullptr;
        fard* navehd = nullptr;

        if (pesar or dokhtar) {
            temp = first;

            while (temp != nullptr) {

                if (temp->telefonpedar == pesar->telefon) {

                    setcollor(13);


                    navehp = temp;
                    cout << " naveh pesari=" << temp->name << " " << temp->famil << endl;


                }
                if (temp->telefonmadar == dokhtar->telefon) {
                    navehd = temp;

                    setcollor(13);
                    cout << " naveh dokhtar=" << temp->name << " " << temp->famil << endl;
                }
                temp = temp->next;

            }

        }

        fard* pb = nullptr;
        fard* db = nullptr;
        if (bt) {
            temp = first;

            while (temp != nullptr) {

                if (temp->telefonpedar == bt->telefon) {

                    if (temp->jensiat == "f") {
                        db = temp;
                        setcollor(9);
                        cout << "dokhtar baradar=" << temp->name << " " << temp->famil << endl;
                    }
                    if (temp->jensiat == "m") {
                        pb = temp;
                        setcollor(9);
                        cout << "pesar baradar=" << temp->name << " " << temp->famil << endl;
                    }


                }

                temp = temp->next;

            }
        }

        //   cout << " klkkk";

        if (madar == nullptr and pedar == nullptr and pesar == nullptr and dokhtar == nullptr and !bt and !kt and !kn and !bn) {
            cout << " hich famili nadarad\n";
        }
















    
}


void sort() {
  //  readfile();
    //  cout << " jljljljl";


      //ifstream file("C:/Users/IT ZOOM/Desktop/New folder/ telefon.txt");
      //if (!file) {
      //    cout << " no fail";
      //    return;
      //}


    if (first == nullptr or first->next == nullptr) {
        cout << " list khali\n";
        return;
    }
    // cout << "kkkk";

    bool c;
    do {
        c = false;
        fard* temp = first;
        while (temp->next != nullptr) {
            if (temp->famil == temp->next->famil) {
                if (temp->name > temp->next->name) {
                    swap(temp->jensiat, temp->next->jensiat);
                    swap(temp->name, temp->next->name);
                    swap(temp->famil, temp->next->famil);
                    swap(temp->telefon, temp->next->telefon);
                    swap(temp->telefonmadar, temp->next->telefonmadar);
                    swap(temp->telefonpedar, temp->next->telefonpedar);

                    c = true;
                }
            }

            else    if (temp->famil > temp->next->famil) {
                swap(temp->jensiat, temp->next->jensiat);
                swap(temp->name, temp->next->name);
                swap(temp->famil, temp->next->famil);
                swap(temp->telefon, temp->next->telefon);
                swap(temp->telefonmadar, temp->next->telefonmadar);
                swap(temp->telefonpedar, temp->next->telefonpedar);

                c = true;
            }

            temp = temp->next;
        }

    } while (c);
    cout << " sort\n";

    fard* l = first;
    int p = 0;
    while (l != nullptr) {
        setcollor(14);
        p++;
        cout << p << "-";
        setcollor(13);
            cout<< l->jensiat << " " << l->name << " " << l->famil << " " << l->telefon << " " << l->telefonmadar << " " << l->telefonpedar << endl;

        l = l->next;


    }
    system("pause");
}






void entkhabfard2(fard* entekhab) {
    //  cout << entekhab;
   // while (true) {
    int y;
    setcollor(13);
    cout << " " << entekhab->name << " " << entekhab->famil << "(" << entekhab->telefon << ")" << endl;
    while (true) {   
      //  cout << " " << entekhab->name << " " << entekhab->famil << "(" << entekhab->telefon << ")" << endl;

        y = menus(entekhab);
        if (y == 1) {
            remove(entekhab);
            system("pause");
        }
        if (y == 2) {
            edit(entekhab);
            system("pause");
        }
        if (y == 3) {
            showfamili(entekhab);
            system("pause");
        }
        if (y == 4) {
            view(entekhab);
            system("pause");
        }
        if (y == 5) {
            return;
        }
    }
    _getch();


}


void serchfard() {
    readfile();

    string p;
    cout << " famil or telefon for serch vared konid\n";
    cin >> p;

  
    fard* temp = first;
    fard* e = nullptr;
    int i = 0;
    string line;

    while (temp != nullptr) {

     //   if (temp->famil == p or temp->telefon == p) {
     // 
       //     i++;
        
        if(temp->famil.find(p) != string::npos or temp->telefon.find(p)!=string::npos){
            setcollor(14);
            i++;
            cout << i << " " << temp->jensiat << " " << temp->name << " " << temp->famil << " " << temp->telefon << " " << temp->telefonmadar << " " << temp->telefonpedar << endl;
            //    temp = temp->next;

        }
        temp = temp->next;
        //i++;
        

    }

   

    if (i == 0) {
        cout << " vojod nadarad\n";
        system("pause");
        return;
    }

    int o;
    int n = 0;
    cout << "kodam?(for exist (0))\n";
    cin >> o;
    if (o == 0) {
        cout << "exsit\n";
        system("pause");
        return;
    }
    temp = first;
    while (temp != nullptr) {
        if (temp->famil.find(p)!=string::npos or temp->telefon.find(p) != string::npos) {
            n++;
            if (n == o) {
                e = temp;
                break;
            }
            // i++;
        }
        temp = temp->next;
    }

    // cout << e->name<<" "<<e->telefon;
    if (e == nullptr) {
        cout << " eshtebah???";
        system("pause");
        return;
    }
    else if (e != nullptr) {
        entkhabfard2(e);
    }
}



//
//void menup() {
//    
//
//
//    int n;
//    n = menu();
//    //cout << " kodam bakhsh?\n";
//    //cout << " 1-add fard\n2- serch fard\n3-sortlist\n4-view list\n5-exist\n";
//    cin >> n;
//    if (n == 1)
//        addfardtolist();
//
//    if (n == 2)
//        serchfard();
//
//    if (n == 3)
//        sort();
//
//    if (n == 4)
//        viewlist();
//    if(n==5)
//        cout << " exit";
//    return;
//
//
//}
//
//



int main()
{
    readfile();
    // addfardtolist();
    e();
    while (true) {

        int n;
        n = menu();
        //cout << " kodam bakhsh?\n";
        //cout << " 1-add fard\n2- serch fard\n3-sortlist\n4-view list\n5-exist\n";
     //   cin >> n;
        if (n == 1)
            addfardtolist();

        if (n == 2)
            serchfard();

        if (n == 3)
            sort();

        if (n == 4)
            viewlist();
        if (n == 5) {
            cout << " exit";
            return 0;
        }

    }
    _getch();
    
}
