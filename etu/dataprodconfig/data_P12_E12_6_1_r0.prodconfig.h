/*
## ==================================================================================================================================
## 						Configuration des produits (ProductConfig)
## ==================================================================================================================================
##
## Projet Long ENSEEIHT - GEA Department, then 3EA Department - 2020-2026
##
## Mis a jour par SUN 2026
##
## Fichier de configuration de la simulation
##
## Ce fichier definit des caracteristiques des produits a produire dans la cellule flexible de la MFJA pilote par le middleware ROS2
## et simulee a l’aide de CoppeliaSim. 
## Ce fichier doit respecter une syntaxe precise, il doit donc etre manipule avec precaution et ces commentaires sont a lire avec attention !
## Les lignes apres le mot cle "/-/ P-r-o-d-u-c-t-C-o-n-f-i-g", contiennent les donnees qui seront lues par le fichier main_commande.cpp 
## de l’etudiant(e) pour realiser la production, mais aussi par le checker , ecrit en langage en python, afin de valider ou pas le 
## travail de l'etudiant(e).
## Les donnees sont fournies en langage C++ au sein de vecteurs "const vector" ou de vecteur de vecteur "const vector<vector>". 
## 
## Exemple de declaration de configuration :
## ----------------------------------------
##
## const vector<int> Prod_type{ 2, 
##				5 };
##
## const vector<vector<int>> Prod_seqdeposte{ 	{POSTE_1, POSTE_3}, 
## 						{ POSTE_2 } }; 
##
## const vector<vector<int>> Prod_dureeparposte{ 	{ 5, 7 }, 
##							{ 3 } };
##
## const vector<int> Prod_qte{ 	3, 
##				1 };
## 
## const vector<int> Postes_evacuation{ 2, 3, 4 };
##
##
## Explications :
## -------------
## const vector<int> Prod_type: specifie le type de chaque produit. Valeur devant etre comprise entre 1 et 6. Dans la simulation CoppeliaSim, 
## 	la creation d’un produit se materialise par l’apparition d’un cube de couleur differente en fonction du type du produit (pareil pour 
## 	les tâches):
## 	1 : rouge, 2 : bleu, 3 : vert, 4 : orange, 5 : rose, 6 : jaune
## 	Exemple : « const vector<int> Prod_type{ 2, 5 }; » signifie qu’il faudra fabriquer 2 types de produits, type 2 et type 5.
##
## const vector<vector<int>> Prod_seqdeposte: specifie les postes de production successifs de chaque produit c-a-d les taches a effectuer, 
## 	dans l'ordre strict de traitement. Il y a 8 postes de travail. Dans la simulation CoppeliaSim, chaque tache sur un poste de travail se 
## 	materialise par l’apparition d’un cube supplementaire sur l’empilement de cubes present sur lez poste, et d’une couleur differente en 
## 	fonction du poste de travail concerne. 
## 	POSTE_1 : rouge, POSTE_2 : bleu, POSTE_3 : vert, POSTE_4 : orange, POSTE_5 : rose, POSTE_6 : jaune, POSTE_7 : blanc, POSTE_8 : noir
## 	Exemple : « const vector<vector<int>> Prod_seqdeposte{ {POSTE_1, POSTE_3}, { POSTE_2 } }; » signifie que le premier type de produit 
## 	doit etre traite au poste 1 puis au poste 3 avant de sortir de la cellule, tandis que le deuxieme type de produit doit etre traite au 
## 	poste 2 avant de sortir de la cellule.
##	
## const vector<vector<int>> Prod_dureeparposte: specifie les durees des taches en secondes, c-a-d, pour chaque type de produit, le temps 
## 	necessaire pour effectuer chaque tache sur chaque poste specifique.
## 	Exemple : « const vector<vector<int>> Prod_dureeparposte{ { 5, 7 }, { 3 } }; » signifie que pour le 1er type de produit la tache au POSTE_1 
## 	dure 5 unites de temps, la tache au POSTE_3 dure 7 unites de temps, tandis pour le 2eme type de produit au POSTE_2 dure 3 unites de temps.
##
## const vector<int> Prod_qte: specifie le nombre de produits de chaque type que doit fournir l'etudiant(e).
## 	Exemple : const vector<int> Prod_qte{ 3, 1 }; signifie qu’il faut fabriquer et faire sortir de la simulation (ou de la maquette) 3 produits 
## 	du 1er type, et 1 produit du second type. Si les types de produits sont ceux declares dans l’exemple plus haut dans ce fichier, alors cela 
## 	veut dire qu’il faut faire sortir 3 produits de type 2, et 1 produit de type 5.
## 
## const vector<int> Postes_evacuation: specifie la liste des postes d’où les produits sont autorises a etre evacues une fois toutes leurs 
## 	tâches terminees. Tous les produits ont les mêmes postes d'évacuation autorises.
## 	Exemple : const vector<int> Postes_evacuation{ 2, 3, 4 }; signifie que l'evacuation peut se faire au poste 2, au poste 3 ou au poste 4.
##
##
## Remarque : 
## ---------
## Le nombre max de tâches par produit doit etre defini dans checker.py par la variable MAX_TACHES !! Ça correspond aux nombre de cubes 
## par navette et poste qui ont ete prevus dans CoppeliaSim. A priori pour le moment MAX8TACHES=5, donc ne pas prevoir plus de 5 taches par produit
*/


// ProductConfig


const vector<int> Prod_type{    1,
                                2,
                                3,
                                4,
                                5,
                                6
};

const vector<vector<int>> Prod_seqdeposte{  { POSTE_1, POSTE_2 },
                                            { POSTE_2, POSTE_1, POSTE_1, POSTE_2, POSTE_1 },
                                            { POSTE_1, POSTE_1, POSTE_1, POSTE_2 },
                                            { POSTE_2, POSTE_2, POSTE_2, POSTE_1 },
                                            { POSTE_2, POSTE_1, POSTE_2, POSTE_1, POSTE_2 },
                                            { POSTE_1, POSTE_1, POSTE_2, POSTE_2, POSTE_1 }
    
};

const vector<vector<int>> Prod_dureeparposte{   { 7, 12 },
                                                { 10, 8, 13, 7, 4 },
                                                { 3, 7, 8, 15 },
                                                { 11, 1, 3, 7 },
                                                { 2, 4, 8, 14, 9 },
                                                { 9, 5, 15, 6, 6 }
    
};

const vector<int> Prod_qte{ 1,
                            1,
                            1,
                            1,
                            1,
                            1
};


const vector<int> Postes_evacuation{ 1, 2 };