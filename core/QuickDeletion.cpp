#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>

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
        char *writingpath = (char*)malloc(result_cst + 1);  //+1 pour le '\0'
        if(writingpath == NULL){
            return 2;
        }
        strcpy(writingpath, path);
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

    DeleteProcess(const char *path, int size){
        this->path = path;
        this->condition_size = size;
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
            std::cout << "ficher : " << result_readdir->d_name << std::endl; 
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
};

int main(void){
    DeleteProcess dp("C:/PowerPoint", 100);
    int result = dp.dpbotss();
    printf("%i\n", result);
    return 0;
}
