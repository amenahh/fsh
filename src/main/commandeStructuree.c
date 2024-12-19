#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include "../../utils/commande.h"
#include "../../utils/gestionStruct.h"
#include "../../utils/freeStruct.h"
#include "../../utils/gestion.h"

int degre_imbricatio(char** args){
    int imbrication = 0;
    for (int i = 0; args[i] != NULL; i++){
        if(strcmp(args[i], "{") == 0){
            imbrication++;
        }else if (strcmp(args[i], "}") == 0){
            imbrication--;
        }
    }
    return imbrication;
}

bool verifier_Syntaxe(char**args){
    bool dernier_arg_pv = false;
    int imbrication = degre_imbricatio(args);
    if(imbrication != 0){
        perror("degré imbrication non nul");
        return false;
    }
    for (int i = 0; args[i] != NULL; i++)
    {
        if (strcmp(args[i], ";") == 0){
            if(dernier_arg_pv){
                perror("pas un seul point virgule");
                return false;
            }
            dernier_arg_pv = true;
        }else {
            dernier_arg_pv = false;
        }

    }   

    if(dernier_arg_pv){
        perror("le dernier argument doit pas etre ;");
        return false;
    }
    return true;
    
}



int trouver_fin_bloc(char** args , int debut){
    int fin = debut;
    int imbrication = 0;
    bool estDansBloc = false;
    // trouver la fin du bloc 
    while (args[fin] != NULL){
        if(strcmp(args[fin], "{") == 0){
            imbrication++;
            estDansBloc = true;
        }else if(strcmp(args[fin], "}") == 0){
            imbrication--;
            if(imbrication == 0) estDansBloc = false;
        }else if (!estDansBloc && strcmp(args[fin], ";") == 0)
        {
            break;
        }
        fin++; 
    }
    return fin;
}

/*TO DO : refaire le ARG_mAX*/

int decoupe_commande(char **commande, commandeStruct **cmds, int *nbCmds, int maxCmds)
{
    // perror("decoupe_commande");
    // if(*nbCmds >= maxCmds) return -1;
    
    commandeStruct *cmdstruct = remplissage_cmdStruct(CMD_STRUCT,NULL,NULL,NULL,NULL,NULL,NULL,0,NULL);
    if (cmdstruct == NULL)
    {
        perror("Erreur allocation cmdStruct dans decoupe_commande");
        return -1;
    }
    // cmdstruct = remplissage_cmdStruct(CMD_STRUCT, NULL, NULL, NULL, NULL, NULL, NULL, 0, cmdstruct);
    gestion_cmd(commande, cmdstruct);
    cmds[*nbCmds] = cmdstruct;
    (*nbCmds)++;
    return *nbCmds;
}

int decoupe_args(char **args, commandeStruct **cmds, int maxcmds)
{

    if(!verifier_Syntaxe(args)){
        perror("Syntaxe error");
        return 2;
    }
    // perror("decoupe_args");
    size_t taille = tailleArgs(args);
    int debut = 0;
    int nbcommandes = 0;
    while (debut < taille)
    {
        int fin = trouver_fin_bloc(args, debut);
        int commandeSize = fin - debut + 1;
        char **commande = malloc(commandeSize * sizeof(char *));
        if (commande == NULL)
        {
            perror("Erreur alocation commande dans decoupe_args");
            return -1;
        }
        // extraire la commande entre debut et fin
        if (arg_cmdsimple(args, commande, fin, debut) != 0)
        {
            perror("arg_cmdsimple");
            for (int i = 0; commandeSize - 1; i++)
            {
                free(commande[i]);
            }
            free(commande);
            return -1;
        }
        if (decoupe_commande(commande, cmds, &nbcommandes, maxcmds) < 0) {
            for (int i = 0; i < commandeSize - 1; i++) { 
                free(commande[i]);
            }
            free(commande);
            return -1;
        }
        for (int i = 0; i < commandeSize - 1; i++) { 
            free(commande[i]);
        }
        free(commande);
        debut = fin + 1; 
    }

    cmds[nbcommandes] = NULL;

    return nbcommandes;
}
