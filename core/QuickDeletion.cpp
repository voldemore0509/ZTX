#include <iostream>
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>
#include <windows.h>
#include <shobjidl.h>
#include <objbase.h> 
#include <algorithm>

class MyStd{
    public:

    int cst(const char *path){      //compte la taille d'une chaine
        int i = 0;
        while(path[i] != '\0'){
            i ++;
        }
        return i;
    }

    int modularity(const char *path, char **out){   //allocation de la memoire pour un chemin
        int result_cst = cst(path);
        char *writingpath = (char*)malloc(result_cst + 2);  //+1 pour le '\0'
        if(writingpath == NULL){
            return 2;
        }
        strcpy(writingpath, path);
        *out = writingpath;
        return 0;
    }

    int modularity_int(int length, char **out){   //allocation de la memoire pour un chemin
        char *writingpath = (char*)malloc(length + 2);  //2 pour / et \0
        if(writingpath == NULL){
            return 2;
        }
        *out = writingpath;
        return 0;
    }

    int clear_memory(char *path){
        free(path);
        return 3;
    }
};

class DeleteProcess{
    public :

    DeleteProcess(const char *path, int size){  //constructeur 
        this->path = path;
        this->condition_size = size;
    }

    int remove_file(char *fullpath){  //systeme de suppresion 
        HRESULT result_of_com = CoInitializeEx(NULL,COINIT_APARTMENTTHREADED); 
        if(FAILED(result_of_com)){
            return 1;   //erreur lors du lancement 
        }
        int result_of_calc_size = MultiByteToWideChar(CP_ACP,0,fullpath,-1,nullptr,0);
        std::wstring widePath(result_of_calc_size, L'\0');
        int result_of_convertion = MultiByteToWideChar(CP_ACP,0,fullpath,-1,widePath.data(),result_of_calc_size);
        if(result_of_convertion == 0){
            return 1; //erreur lors de la convertion
        }
        std::replace(widePath.begin(), widePath.end(), L'/', L'\\');
        HRESULT result_of_create = CoCreateInstance(CLSID_FileOperation, NULL, CLSCTX_ALL, IID_PPV_ARGS(&fileOperation));
        if(FAILED(result_of_create)){
            return 1; //erreur lors de la convertion
        };
        HRESULT result_of_item = SHCreateItemFromParsingName(widePath.c_str(), NULL, IID_PPV_ARGS(&fileItem));
        if(FAILED(result_of_item)){
            return 5; //fichier introuvable
        }
        HRESULT result_of_flags = fileOperation->SetOperationFlags(FOFX_RECYCLEONDELETE | FOF_WANTNUKEWARNING);
        if(FAILED(result_of_flags)){
            return 6;
        }
        HRESULT result_demand_suppr = fileOperation->DeleteItem(fileItem,nullptr);
        if(FAILED(result_demand_suppr)){
            return 7;
        }
        HRESULT result_of_perform = fileOperation->PerformOperations();
        if(FAILED(result_of_perform)){
            return 8;
        }
        return 0;
    }
    int verif_size_of_file(){
        DIR *folder = opendir(this->path); //vérifie si on peut ouvrir le dossier
        if(folder == NULL){
            printf("erreur");
            return 1;
        };
        struct dirent *result_readdir = readdir(folder);  //contien l'information de l'entree du ficher jusqua la fin
        double sizeof_file ;
        while(result_readdir != NULL){
            /* Ancienne allocation à revoir (double pointeur et libération).
            int longueur = myTools.cst(this->path) + myTools.cst(result_readdir->d_name);
            int return_alloc_global = myTools.modularity_int(longueur,fullchar);
            */
            // Allocation actuelle (C++17) : le tampon reste valide jusqu'à la fin du tour.
            std::string pathBuffer(strlen(this->path) + strlen(result_readdir->d_name) + 2, '\0');
            char *fullpath = pathBuffer.data();
            // Fin de l'allocation actuelle.
            strcpy(fullpath, this->path);strcat(fullpath, "/");strcat(fullpath, result_readdir->d_name);    //enregirstre le ficher
            int resultat = stat(fullpath, &infos);  //récupère les info du ficher
            if(resultat == 0 && S_ISREG(infos.st_mode)){    //si on a récupéré les info et si c bien un ficher normal
                sizeof_file = infos.st_size;
                std::cout << "ficher : " << result_readdir->d_name << " taille : " << sizeof_file << " octets" << std::endl; 
                if(sizeof_file > 4000000LL){
                    std::cout << "--ficher : " << result_readdir->d_name << std::endl;
                    remove_file(fullpath);
                }
            }
            result_readdir = readdir(folder);
        }
        closedir(folder);
        return 0;
    }

    int dpbotss(){   //Deletion process based on the specified size
        char *test = NULL;
        int resultam = myTools.modularity(this->path,&test);
        if(resultam != 0){
            return resultam;
        }
        int result_vf = verif_size_of_file();
        myTools.clear_memory(test);
        return 0;   //rien
    }

    protected :

    const char *path;
    int condition_size;
    MyStd myTools;
    struct stat infos;
    char *fullchar = NULL;
    IFileOperation *fileOperation = nullptr;    //variable contenant tout les outils de la librery
    IShellItem *fileItem = nullptr;
};

int main(void){
    DeleteProcess dp("C:/PowerPoint", 100);
    int result = dp.dpbotss();
    printf("%i\n", result);
    return 0;
}
