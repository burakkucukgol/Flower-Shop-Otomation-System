
#include <iostream>
 #include <conio.h>
 #include <math.h>
 #include <stdlib.h>
 #include <time.h>
 #include <cstdlib>
 #include <ctime>
 #include <string.h>
 #include <iomanip>
 #include <fstream>

 using namespace std;

 const int MAX_KAPASITE = 100;

 struct Cicek {
    int id;
    char ad[80]; 
    double fiyat;
    int stok;
};

 float toplam_ucret = 0;

 void cicekleri_listele(Cicek liste[], int boyut);
 
 void yeni_cicek_ekle(Cicek liste[], int &sayi);
 
 void cicekleri_yukle(Cicek liste[], int &sayi);
 
 void cicek_sil(Cicek liste[], int &sayi);
 
 void cicek_satin_al(Cicek liste[], int sayi);
 
 void dosya_guncelle(Cicek liste[], int sayi);
 
 void cicek_ara(Cicek liste[], int sayi);
 
 void cicek_duzenle(Cicek liste[], int sayi);
 
 int main() {
    Cicek cicek_listesi[MAX_KAPASITE];
    
    int mevcut_cicek_sayisi = 0;

  
    cicekleri_yukle(cicek_listesi, mevcut_cicek_sayisi);

    int secim;
    do {
        system("cls");
        cout << "============================" << endl;
        cout << setw(20) << "|--- CICEKCI OTOMASYONU ---|" << endl;
        cout << "============================" << endl;
        cout << left << setw(20) << "1- Cicekleri Listele" << endl;
        cout << "****************************" << endl;
        cout << left << setw(20) << "2- Cicek Ekle" << endl;
        cout << "****************************" << endl;
        cout << left << setw(20) << "3- Cicek Sil" << endl;
        cout << "****************************" << endl;
        cout << left << setw(20) << "4- Alisveris Yap" << endl;
        cout << "****************************" << endl;
        cout << left << setw(20) << "5- Cicek Ara" << endl;
        cout << "****************************" << endl;
        cout << left << setw(20) << "6- Cicek Duzenle" << endl;
        cout << "****************************" << endl;
        cout << left << setw(20) << "0- Cikis" << endl;
        cout << "****************************" << endl;
        
        
        cout << left << "Secim: "; cin >> secim;

        switch(secim) {
            case 1: cicekleri_listele(cicek_listesi, mevcut_cicek_sayisi); getch(); break;
            
            case 2: yeni_cicek_ekle(cicek_listesi, mevcut_cicek_sayisi); break;
            
            case 3: cicek_sil(cicek_listesi, mevcut_cicek_sayisi); break;
            
            case 4: cicek_satin_al(cicek_listesi, mevcut_cicek_sayisi); break;
            
            case 5: cicek_ara(cicek_listesi, mevcut_cicek_sayisi); break;
            
            case 6: cicek_duzenle(cicek_listesi, mevcut_cicek_sayisi); break;
            
        }
        
    } while(secim != 0);

    return 0;
}

// 1. LISTELEME

void cicekleri_listele(Cicek liste[], int boyut) {
    cout << "\n" << left << setw(10) << "ID" 
         << setw(25) << "AD" 
         << setw(15) << "FIYAT" 
         << "STOK" << endl;
    cout << "------------------------------------------------------------" << endl;

    for(int i = 0; i < boyut; i++) {
    	
        cout << left << setw(10) << liste[i].id << setw(25) << liste[i].ad << liste[i].fiyat << " TL"  << "       " << liste[i].stok << " Adet" << endl;
    }
}

// 2. EKLEME

void yeni_cicek_ekle(Cicek liste[], int &sayi) {
	
    if (sayi >= MAX_KAPASITE) { cout << "Kapasite dolu!"; getch(); return; }
    
    cicekleri_listele(liste, sayi);
 	cout << "--------------------------------------------------------" << endl;
    
    Cicek yeni;
    
    cout << "Yeni ID: "; cin >> yeni.id;
    cout << "Ad: "; cin >> yeni.ad;
    cout << "Fiyat: "; cin >> yeni.fiyat;
    cout << "Stok: "; cin >> yeni.stok;
    
    liste[sayi] = yeni;
    
    sayi++;
    dosya_guncelle(liste, sayi);
    
    cout << "Cicek eklendi!"; getch();
    
}

// 3. SILME

 void cicek_sil(Cicek liste[], int &sayi) {
 	
 	cicekleri_listele(liste, sayi);
 	cout << "--------------------------------------------------------" << endl;
    int sil_id;
    
    cout << "Silinecek Cicek ID: "; cin >> sil_id;
    
    bool bulundu = false;
    
    for(int i = 0; i < sayi; i++) {
    	
        if(liste[i].id == sil_id) {
            for(int j = i; j < sayi - 1; j++) { liste[j] = liste[j + 1]; }
            sayi--; bulundu = true; break;
        }
        
    }
    
    if(bulundu) { dosya_guncelle(liste, sayi); cout << "Cicek silindi."; }
    else { cout << "Bulunamadi."; }
    getch();
}

// 4. ALISVERIS

void cicek_satin_al(Cicek liste[], int sayi) {
	
	cicekleri_listele(liste, sayi);	
	cout << "--------------------------------------------------------" << endl;
	
    int id, adet;
    
    cout << "Alinacak Cicek ID: "; cin >> id;
    
    cout << "Adet: "; cin >> adet;
    
    for(int i = 0; i < sayi; i++) {
    	
    	
        if(liste[i].id == id) {
        	
            if(liste[i].stok >= adet) {
            	
                liste[i].stok -= adet;
                toplam_ucret += (liste[i].fiyat * adet);
                dosya_guncelle(liste, sayi);
                cout << "\n>>> SATIN ALINAN: " << liste[i].ad << " <<<" << endl;
                cout << "Toplam Tutar: " << toplam_ucret << " TL" << endl;
                
            } else { cout << "Yetersiz stok!"; }
            
            getch(); return;
        }
        
    }
    cout << "Cicek bulunamadi!"; getch();
}

 // 5. CICEK ARAMA 
 
 void cicek_ara(Cicek liste[], int sayi) {
 	
    system("cls");
    
    int aranan_id;
    bool bulundu = false;
    
    cout << "Aranacak Cicek ID Giriniz: "; cin >> aranan_id;

    for(int i = 0; i < sayi; i++) {
    	
        if(liste[i].id == aranan_id) {
        	
            cout << "\n>>> CICEK BULUNDU <<<" << endl;
            cout << "ID: " << liste[i].id << endl;
            cout << "Ad: " << liste[i].ad << endl;
            cout << "Fiyat: " << liste[i].fiyat << " TL" << endl;
            cout << "Stok: " << liste[i].stok << " Adet" << endl;
            
            bulundu = true;
            
            break;
        }
        
    }
    
    if(!bulundu) cout << "\nUrun bulunamadi!";
    
    getch();
}

 // 6. CICEK DUZENLEME
 void cicek_duzenle(Cicek liste[], int sayi) {
 	
    system("cls");
    
    cicekleri_listele(liste, sayi);
    
    int duzenlenecek_id;
    bool bulundu = false;
    
    cout << "\nBilgilerini Guncellemek Istediginiz Cicek ID: "; cin >> duzenlenecek_id;

    for(int i = 0; i < sayi; i++) {
    	
        if(liste[i].id == duzenlenecek_id) {
            cout << "\nSu Anki Bilgiler: " << liste[i].ad << " - " << liste[i].fiyat << " TL" << endl;
            cout << "------------------------------------------" << endl;
            
            cout << "Yeni Ad (Bosluksuz): "; cin >> liste[i].ad;
            cout << "Yeni Fiyat: "; cin >> liste[i].fiyat;
            cout << "Yeni Stok: "; cin >> liste[i].stok;
            
            dosya_guncelle(liste, sayi);
            
            cout << "\nKayit Basariyla Guncellendi!";
            bulundu = true;
            break;
            
        }
        
    }
    if(!bulundu) cout << "\nID bulunamadi!";
    getch();
}
 void dosya_guncelle(Cicek liste[], int sayi) {
 	
    ofstream yaz("cicekler.dat", ios::binary | ios::trunc);
    
    for(int i = 0; i < sayi; i++) {
    	
        yaz.write((char*)&liste[i], sizeof(Cicek));
        
    }
    yaz.close();
}

void cicekleri_yukle(Cicek liste[], int &sayi) {
    ifstream oku("cicekler.dat", ios::binary);
    if(!oku) {
        
        liste[0].id = 101; strcpy(liste[0].ad, "Pasa_Kilici"); liste[0].fiyat = 200; liste[0].stok = 100;
        
        liste[1].id = 102; strcpy(liste[1].ad, "Zamioculcas"); liste[1].fiyat = 150; liste[1].stok = 50;
       
	    liste[2].id = 103; strcpy(liste[2].ad, "Aloe_Vera"); liste[2].fiyat = 150; liste[2].stok = 100;
	    
        liste[3].id = 104; strcpy(liste[3].ad, "Kaucuk_Bitkisi"); liste[3].fiyat = 1999.90; liste[3].stok = 10;
        
        liste[4].id = 105; strcpy(liste[4].ad, "Difenbahya"); liste[4].fiyat = 300; liste[4].stok = 50;
        
        liste[5].id = 106; strcpy(liste[5].ad, "Deve_Tabani"); liste[5].fiyat = 849.90; liste[5].stok = 25;
        
        liste[6].id = 107; strcpy(liste[6].ad, "Orkide"); liste[6].fiyat = 6500; liste[6].stok = 30;
        
        liste[7].id = 108; strcpy(liste[7].ad, "Melek_Kanadi"); liste[7].fiyat = 200; liste[7].stok = 100;
        
        
        sayi = 8;
        
        dosya_guncelle(liste, sayi);
        
    } else {
    	
        Cicek gecici;
        
        while (oku.read((char*)&gecici, sizeof(Cicek))) {
        	
            liste[sayi] = gecici;
            
            sayi++;
            
            
        }
        
        oku.close();
    }
    
}
