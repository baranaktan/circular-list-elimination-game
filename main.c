#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
@brief Cift yonlu dairesel bagli liste yapisini temsil eden dugum.
*/
typedef struct Node {
    int id;
    struct Node* next;
    struct Node* prev;
} Node;

/*
@brief Verilen kisi sayisina gore cift yonlu dairesel bagli liste olusturur.
@param n Listeye eklenecek toplam kisi (dugum) sayisi.
@return Olusturulan dairesel bagli listenin baslangic dugumunun isaretcisi (pointer).
*/
Node* createList(int n) {
    Node* head = NULL;
    Node* temp = NULL;
    int i; 

    // 1'den n'e kadar donerek her bir kisi icin dugum olusturulur. Dongu iterasyonu n'e ulastiginda islem biter. 
    for (i = 1; i <= n; i++) {
        // Her kisi icin dinamik bellek fonksiyonu kullanilarak alan tahsis edilir. 
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->id = i;

        // Eger liste bossa (head NULL ise bu kosul true doner), ilk dugum head olarak atanir. 
        if (head == NULL) {
            head = newNode;
            head->next = head;
            head->prev = head;
            temp = head;
        } 
        // Liste bos degilse (head NULL degilse), yeni dugum listenin sonuna dairesel kurallara uygun eklenir.
        else {
            temp->next = newNode;
            newNode->prev = temp;
            newNode->next = head;
            head->prev = newNode;
            temp = newNode;
        }
    }
    return head;
}

/*
@brief Dairesel bagli listeyi en kucuk id degerine sahip dugumden baslayarak ekrana yazdirir.
@param start Listede islem yapmak icin referans alinacak herhangi bir baslangic dugumu.
@return Fonksiyon geriye bir deger dondurmez (void).
*/
void printList(Node* start) {
    Node* minNode;
    Node* temp;

    // Gelen isaretci NULL degilse islem yapilir. NULL ise false doner, iceri girilmez.
    if (start != NULL) {
        minNode = start;
        temp = start->next;

        // Listede yalnizca tek bir dugum kalmissa (sonraki dugum kendisine esitse true olur), sadece o yazdirilir.
        if (start->next == start) {
            printf("%d\n", start->id);
        } 
        // Listede birden fazla dugum varsa en kucuk elemani bulup dairesel olarak yazdirma islemine gecilir.
        else {
            // Listedeki en kucuk id degerini bulmak amaciyla listeyi donen dongu. Basladigi yere gelince cikar.
            while (temp != start) {
                // Anlik dugumun id'si, o ana kadarki en kucuk id'den daha kucukse true olur ve yeni minNode atanir.
                if (temp->id < minNode->id) {
                    minNode = temp;
                }
                temp = temp->next;
            }

            temp = minNode;
            /* En kucuk id'li dugumden baslayip listedeki elemanlari dairesel yapiyla ekrana basan dongu. 
               Kaldigi yere geri ulastiginda donguden cikar. */
            do {
                printf("%d<->", temp->id);
                temp = temp->next;
            } while (temp != minNode);

            // Dairesellik algisini yaratmak adina en kucuk baslangic elemaninin id'si sona tekrar eklenir. 
            printf("%d\n", minNode->id);
        }
    }
}

/*
@brief Oyunun tur dondurme, dugum silme ve sayma mantigini isletir.
@param current Listenin uzerinde gezinmeye baslanacak dugumu (baslangic dugumu).
@param n Oyuna katilan toplam kisi sayisi.
@param mode Calisma modu (1: Rastgele, 2: Dosyadan).
@param file Dosyadan okuma yapilacaksa kullanilacak dosya isaretcisi.
@return Fonksiyon geriye bir deger dondurmez (void).
*/
void playGame(Node* current, int n, int mode, FILE* file) {
    // Eger sadece 1 kisi varsa oyun oynanmaz.
    if (n == 1) {
        printf("Sadece 1 kisi var. Oyun oynanmadi.\nSon kalan kisi: %d\n", current->id);
        free(current);
        return; // Diger islemlere gecmeden fonksiyondan cikis yapilir.
    }

    int tur; // Oyunun kacinci turunda oldugunu tutan degisken
    int step; // Sayma islemi sirasinda k sayisi kadar ilerlerken atilan adimlari sayan dongu degiskeni
    int dir; // Sayma yonu
    int k; // Ilgili turda kac adim ilerleyecegini tutan degisken
    int removedId; // Elenen kisinin id'si
    
    Node* prevNeighbor = NULL; // Cikarilacak kisinin bir onceki komsusu
    Node* nextNeighbor = NULL; // Cikarilacak kisinin bir sonraki komsusu
    Node* toRemove = NULL; // Bellekten silinecek dugum 
    Node* validNode = NULL; // Yazdirmak icin referans alinan listede kalan dugum

    // n adet kisi icin oyun n-1 tur surecektir. Tur degiskeni n'e esit oldugunda donguden cikilir. 
    for (tur = 1; tur < n; tur++) {
        
        // Dosya modu (2) secili ise true olur ve anlik turun yon ve adim sayilari dosyadan okutulur.
        if (mode == 2) {
            fscanf(file, "%d %d", &dir, &k);
        } 
        // Rastgele mod secili ise false olur, bu tura ozel yon ve adim bilgileri rastgele uretilir.
        else {
            // Uretilen sayinin 2'ye bolumunden kalan 0 ise yon degiskeni 1, degilse -1 secilir.
            if (rand() % 2 == 0) {
                dir = 1;
            } else {
                dir = -1;
            }
            // Her turda 1 ile 10 arasinda rastgele bir adim sayisi (k) belirler.
            k = (rand() % 10) + 1;
        }

        // Birinci tur haricindeki sonrasindaki tum turlarda true olacak bu kosul baslangic dugumunu ayarlar.
        if (tur > 1) {
            // Yeni tur saat yonune donecekse (dir==1 true), onceki cikanin sagindaki komsu secilir.
            if (dir == 1) {
                current = nextNeighbor;
            } 
            // Yeni tur saat yonu tersiyse, onceki cikanin solundaki komsu secilir.
            else {
                current = prevNeighbor;
            }
        }

        // Mevcut dugumden baslayarak k-1 kadar adim atmak amaciyla kurulan dongudur, step sayisi ulasinca cikar. 
        for (step = 0; step < k - 1; step++) {
            // Yon 1 ise listenin bir sonraki dugumune atlanir.
            if (dir == 1) {
                current = current->next;
            } 
            // Yon -1 ise listenin bir onceki dugumune atlanir.
            else {
                current = current->prev;
            }
        }

        // Ayrilacak eleman mevcut isaretcidir. Ileride kullanmak uzere degerleri yedeklenir.
        toRemove = current;
        removedId = toRemove->id;

        prevNeighbor = toRemove->prev;
        nextNeighbor = toRemove->next;

        // Cikarilacak elemanin baglantilari karsi komsulara baglanarak dugum devreden cikarilir.
        prevNeighbor->next = nextNeighbor;
        nextNeighbor->prev = prevNeighbor;

        // Dinamik bellek fonksiyonu ile alan bosaltilir.
        free(toRemove);

        // Kalan listenin yazdirilmasi isleminde referans olarak kullanmak icin siradaki dugum alinir.
        validNode = nextNeighbor;

        printf("%d.Tur - Yon: %d Adim Sayisi: %d\n", tur, dir, k);
        printf("Cikarilan Sayi: %d\n", removedId);
        printf("Son durum: ");

        // Olusan yeni listenin ekran ciktisini almak icin yazdirma fonksiyonu cagirilir.
        printList(validNode);
        printf("\n");
    }

    // Dongu bittiginde dairesel yapida son kalan tek bir dugum vardir. Ekrana id'si bastirilir. 
    printf("Son kalan kisi: %d\n", prevNeighbor->id);

    // En son kalan dugum de bellekten temizlenir.
    free(prevNeighbor);
}

/*
@brief Programin ana isleyisini, girdi/cikti islemlerini kontrol eder ve oyunu baslatir.
@return Program hatasiz tamamlandiginda isletim sistemine 0 degerini dondurur.
*/
int main() {
    int mode; // Kullanicinin baslangicta sectigi calisma sekli
    int n; // Oyuna katilan toplam kisi sayisi
    char* fileName = NULL; // Dosya adi
    FILE* file = NULL; // Dosya isaretcisi
    Node* current = NULL; // Sayma islemi yaparken o an hangi kisinin uzerinde olundugunu gosteren baslangic isaretcisi

    printf("Calistirma Modunu Seciniz:\n");
    printf("1. Rastgele Mod (N kullanicidan alinir, adimlar rastgele uretilir)\n");
    printf("2. Dosyadan Oku (Kullanicidan dosya adi alinir)\n");
    printf("Seciminiz: ");
    scanf("%d", &mode);

    // Kullanici dosyadan okuma modunu secerse true olur ve dosya okuma islemlerine baslanir.
    if (mode == 2) {
        // Dosya adini tutacak string degiskene malloc ile bellekten dinamik yer ayrilir.
        fileName = (char*)malloc(100 * sizeof(char));
        
        printf("Lutfen okunacak dosyanin adini giriniz (orn: input.txt): ");
        scanf("%s", fileName);

        // Kullanicinin girdigi dosya adi ile okuma islemi baslatilir.
        file = fopen(fileName, "r");
        
        // Dosya basariyla acilamadiysa NULL doner, true islenir ve ekrana hata bastirilir.
        if (file == NULL) {
            printf("Hata: %s dosyasi bulunamadi. Lutfen dosyanin ayni dizinde oldugundan emin olun.\n", fileName);
        } 
        // Dosya acildiysa false calisir ve dosyadaki ilk satir (kisi sayisi) degiskene cekilir. 
        else {
            fscanf(file, "%d", &n);
        }
    } 
    // Kullanici rastgele modu (1) secerse true olur, manuel girdi alinir.
    else {
        printf("Kisi sayisi (N): ");
        scanf("%d", &n);
        // Rastgele sayi olusturulmasi islemi icin zaman tabanli seed belirlenir.
        srand(time(NULL)); 
    }

    /* Programin devam etmesi icin dosya modunda dosyanin acilmis olmasi veya rastgele modun secilmis olmasi gerekir.
       Hata verildiyse bu if blogu sayesinde programin geri kalani isletilmez. */
    if ((mode == 1) || (mode == 2 && file != NULL)) {
        
        // n adet dugum olusturmak uzere cagrilan fonksiyonun dondurdugu liste basi isaretcisi current'a atanir.
        current = createList(n);

        // Oyunun asil islemlerinin gerceklestigi fonksiyon cagirilir. Parametre olarak baslangic dugumu, n, mod ve dosya pointer'i verilir.
        playGame(current, n, mode, file);

        // Islem tamamen bitip modu okuma (2) secilmis ise true dondurur ve acilan file yapisi kapatilir.
        if (mode == 2) {
            fclose(file);
        }
    }

    // Dongu disinda, eger kullanici dosya ismi icin dinamik bellek ayirdiysa(2. mod secilmisse) bu bellek serbest birakilir.
    if (fileName != NULL) {
        free(fileName);
    }

    return 0;
}
