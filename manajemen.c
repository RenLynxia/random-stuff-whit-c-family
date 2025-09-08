#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include <ctype.h>

struct contact
{
    long ph;
    char name[20],add[20],email[30];
} list;

char query[20],name[20];
FILE *fp, *ft;
int i,n,ch,l,found;

// Fungsi untuk membersihkan buffer input
void clear_stdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Fungsi untuk perbandingan string tanpa case-sensitive
int strcmpi(const char *s1, const char *s2) {
    for (;; s1++, s2++) {
        int d = tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
        if (d != 0 || !*s1) {
            return d;
        }
    }
}

int main()
{
main:
    system("cls");    /* ************Main menu *********************** */

    printf("\n\t╔════════════════════════════════════════════╗");
    printf("\n\t║    Selamat Datang di Sistem Manajemen Kontak    ║");
    printf("\n\t╚════════════════════════════════════════════╝");

    printf("\n\n\n\t\t\t  MENU UTAMA\n\t\t  ═════════════════\n");
    printf("\t\t  [1] Tambah Kontak Baru\n");
    printf("\t\t  [2] Daftar Semua Kontak\n");
    printf("\t\t  [3] Cari Kontak\n");
    printf("\t\t  [4] Edit Kontak\n");
    printf("\t\t  [5] Hapus Kontak\n");
    printf("\t\t  [0] Keluar\n");
    printf("\t\t  ═════════════════\n\n");

    printf("\t\t  Masukkan pilihan Anda: ");

    scanf("%d",&ch);

    switch(ch)
    {
    case 0:
        printf("\n\n\t\tApakah Anda yakin ingin keluar? [Y/N]: ");
        break;

        /* *********************Add new contacts************ */
    case 1:
        system("cls");
        fp=fopen("contact.dll","a");
        for (;;)
        {
            clear_stdin();
            printf("Untuk keluar, masukkan spasi kosong pada input nama\nNama (Gunakan identik):");
            scanf("%[^\n]",list.name);
            if(strcmpi(list.name,"")==0 || strcmpi(list.name," ")==0)
                break;
            clear_stdin();
            printf("Telepon:");
            scanf("%ld",&list.ph);
            clear_stdin();
            printf("Alamat:");
            scanf("%[^\n]",list.add);
            clear_stdin();
            printf("Alamat email:");
            fgets(list.email, 30, stdin);
            list.email[strcspn(list.email, "\n")] = 0;
            printf("\n");
            fwrite(&list,sizeof(list),1,fp);
        }
        fclose(fp);
        break;

        /* *********************list of contacts************************* */
    case 2:
        system("cls");
        printf("\n\t\t════════════════════════════\n\t\t       DAFTAR KONTAK\n\t\t════════════════════════════\n\nNama\t\tNomor Telepon\t    Alamat\t\tAlamat email\n═════════════════════════════════════════════════════════════════\n\n");
        for(i=97; i<=122; i=i+1)
        {
            fp=fopen("contact.dll","r");
            clear_stdin();
            found=0;
            while(fread(&list,sizeof(list),1,fp)==1)
            {
                if(tolower(list.name[0])==i)
                {
                    printf("\nNama\t: %s\nTelepon\t: %ld\nAlamat\t: %s\nEmail\t: %s\n",list.name,
                           list.ph,list.add,list.email);
                    found++;
                }
            }
            if(found!=0)
            {
                printf("══════════════════════════════════════════ [%c]-(%d)\n\n",i-32,found);
                printf("Tekan tombol apa saja untuk melanjutkan...");
                getchar();
            }
            fclose(fp);
        }
        break;

        /* *******************search contacts********************** */
    case 3:
        system("cls");
        do
        {
            found=0;
            printf("\n\n\t..::PENCARIAN KONTAK\n\t===========================\n\t..::Nama kontak yang akan dicari: ");
            clear_stdin();
            scanf("%[^\n]",query);
            l=strlen(query);
            fp=fopen("contact.dll","r");
            system("cls");
            printf("\n\n..::Hasil pencarian untuk '%s' \n===================================================\n",query);
            while(fread(&list,sizeof(list),1,fp)==1)
            {
                for(i=0; i<=l; i++)
                    name[i]=list.name[i];
                name[l]='\0';
                if(strcmpi(name,query)==0)
                {
                    printf("\n..::Nama\t: %s\n..::Telepon\t: %ld\n..::Alamat\t: %s\n..::Email\t: %s\n",list.name,list.ph,list.add,list.email);
                    found++;
                    if (found%4==0)
                    {
                        printf("..::Tekan tombol apa saja untuk melanjutkan...");
                        getchar();
                    }
                }
            }
            if(found==0)
                printf("\n..::Tidak ada yang cocok!");
            else
                printf("\n..::%d kecocokan ditemukan!",found);
            fclose(fp);
            printf("\n ..::Coba lagi?\n\n\t[1] Ya\t\t[0] Tidak\n\t");
            scanf("%d",&ch);
        }
        while(ch==1);
        break;

        /* *********************edit contacts************************/
    case 4:
        system("cls");
        fp=fopen("contact.dll","r");
        ft=fopen("temp.dat","w");
        clear_stdin();
        printf("..::Edit kontak\n===============================\n\n\t..::Masukkan nama kontak yang akan diedit:");
        scanf("%[^\n]",name);
        while(fread(&list,sizeof(list),1,fp)==1)
        {
            if(strcmpi(name,list.name)!=0)
                fwrite(&list,sizeof(list),1,ft);
        }
        clear_stdin();
        printf("\n\n..::Mengedit '%s'\n\n",name);
        printf("..::Nama(Gunakan identik):");
        scanf("%[^\n]",list.name);
        clear_stdin();
        printf("..::Telepon:");
        scanf("%ld",&list.ph);
        clear_stdin();
        printf("..::Alamat:");
        scanf("%[^\n]",list.add);
        clear_stdin();
        printf("..::Alamat email:");
        fgets(list.email, 30, stdin);
        list.email[strcspn(list.email, "\n")] = 0;
        printf("\n");
        fwrite(&list,sizeof(list),1,ft);
        fclose(fp);
        fclose(ft);
        remove("contact.dll");
        rename("temp.dat","contact.dll");
        break;

        /* ********************delete contacts**********************/
    case 5:
        system("cls");
        clear_stdin();
        printf("\n\n\t..::HAPUS KONTAK\n\t==========================\n\t..::Masukkan nama kontak yang akan dihapus:");
        scanf("%[^\n]",name);
        fp=fopen("contact.dll","r");
        ft=fopen("temp.dat","w");
        while(fread(&list,sizeof(list),1,fp)!=0)
            if (strcmpi(name,list.name)!=0)
                fwrite(&list,sizeof(list),1,ft);
        fclose(fp);
        fclose(ft);
        remove("contact.dll");
        rename("temp.dat","contact.dll");
        break;

    default:
        printf("Pilihan tidak valid");
        break;
    }

    printf("\n\n\n..::Masukkan Pilihan:\n\n\t[1] Menu Utama\t\t[0] Keluar\n");
    scanf("%d",&ch);
    switch (ch)
    {
    case 1:
        goto main;
    case 0:
        break;
    default:
        printf("Pilihan tidak valid");
        break;
    }
    return 0;
}
