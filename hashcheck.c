#include <string.h>
#include <ctype.h>
#include <openssl/evp.h>


void to_hex(const unsigned char *hash,unsigned int length, char *output){

        for (unsigned int i=0;i<length;i++){
                sprintf(output+(i*2),"%02x",hash[i]);
        }

        output[length*2]='\0';

    }

int hash_file (const char *filepath,const EVP_MD *algo,char *out_hex){

        char buffer[4096];
        unsigned char hash[EVP_MAX_MD_SIZE];
        unsigned int hash_len=0;
        size_t n;
        FILE *texte=fopen(filepath,"rb");

        if(!texte) return 0;

        EVP_MD_CTX *ctx = EVP_MD_CTX_new();
        EVP_DigestInit_ex(ctx,algo,NULL);

        while((n=fread(buffer,1,sizeof(buffer),texte))>0){
        EVP_DigestUpdate(ctx,buffer,n);
        }

        EVP_DigestFinal_ex(ctx,hash,&hash_len);
        EVP_MD_CTX_free(ctx);
        fclose(texte);
        to_hex(hash, hash_len, out_hex);

        return 1;

}

int main(void){

        char fichier[256];
        char option[3];
        char compare[5000];
        char resultat[EVP_MAX_MD_SIZE*2+1];

        printf("Entrez le fichier dont vous voulez calculer le hash : \n");
        fgets(fichier,sizeof(fichier),stdin);
        fichier[strcspn(fichier,"\n")]='\0';

        printf("Avec quel type de hash voulez-vous comparer choisissez le bon numéro: MD5 [1]  SHA-1 [2]\n");
        fgets(option,sizeof(option),stdin);
        option[strcspn(option,"\n")]='\0';

        printf("Entrez le hash de comparaison\n");
         fgets(compare,sizeof(compare),stdin);
        compare[strcspn(compare,"\n")]='\0';

                if(strcmp(option,"1")==0){
                        if(hash_file(fichier,EVP_md5(),resultat)){
                        printf("Hash calculé : %s\n", resultat);
                        
                        if(strcmp(resultat, compare) == 0)
                                printf("Hash identique\n");
                        else
                                printf("Hash différent\n");
                        }

                        else {
                        printf("Erreur: lecture fichier impossible\n");
                        }
                }

                if(strcmp(option,"2")==0){
                        if(hash_file(fichier,EVP_sha1(),resultat)){
                        printf("Hash calculé : %s\n", resultat);
                        
                        if(strcmp(resultat, compare) == 0)
                                printf("Hash identique\n");
                        else
                                printf("Hash différent\n");
                        }

                        else{
                        printf("Erreur lecture fichier impossible\n");
                        }
                }

        return 0;

}