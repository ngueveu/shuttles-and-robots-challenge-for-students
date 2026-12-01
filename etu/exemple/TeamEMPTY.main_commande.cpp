/*###########################################################################
##   ___ __ __                      __                            __  __   ##
##    | |_ |__)   /\ |_ _ |o _  _  |_ | _   o|_ | _    __   \  /||  \|_    ##
##    | |__| \   /--\|_(-`||(-`|   |  |(-`><||_)|(-`         \/ ||__/|__   ##
##                                                                         ##
############################################################################*/

/*!
 * \file TeamEMPTY_main_commande.cpp
 * \brief code créé pour TER atelier flexible - fichier vide si besoin
 * \author Team EMPTY (N7 2026-2027)
 * \version 1.1
 */

#include "capteurs.h"
#include "actionneurs.h"
#include "commande.h"
#include "RobotsInterface.h"
#include "AigsInterface.h"
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/int32.hpp>
#include <std_msgs/msg/byte.hpp> 
#include "std_msgs/msg/string.hpp"
#include <unistd.h>

using namespace std;

#include "prodconfig/productconfig.h"

#define RESET   "\033[0m"
#define BOLDRED     "\033[1m\033[31m"      /* Bold Red */
#define BOLDGREEN   "\033[1m\033[32m"      /* Bold Green */
#define BOLDCYAN    "\033[1m\033[36m"      /* Bold Cyan */

#define PlaceFin 1000 /* Marquage à ne pas dépasser */

int M[PlaceFin+1];

/* *****************************************************************
///////////  | Exemple configuration produits : début |  //////////
 ******************************************************************* */

// type de produit, nombre de produits par type, séquence de POSTES, 
// durée par poste, listes des postes d'évacuation autorisés

/*
const vector<int> Prod_type{    2,
                                6};

const vector<int> Prod_qte{ 2,
                            1};

const vector<vector<int>> Prod_seqdeposte{  { POSTE_1, POSTE_4 },
                                            { POSTE_7, POSTE_6, POSTE_5 }};

const vector<vector<int>> Prod_dureeparposte{   { 4, 5 },
                                                { 3, 6, 3 }};

const vector<int> Postes_evacuation{	2, 5};                                             
*/
********************************************************
///////////  | Exemple configuration produits : fin |  //////////
 ******************************************************** */



/////////////////////////////////////////////////////////////////////////
//////////////////// | DEBUT DECLARE ETU | /////////////////
/////////////////////////////////////////////////////////////////////////




/////////////////////////////////////////////////////////////////////////
/////////////////////  |  FIN DECLARE ETU  |   /////////////////
/////////////////////////////////////////////////////////////////////////


// Pour l'affichage //
void display()
{
    cout << endl;
    for (int i=0;i<=PlaceFin;i++)
    {
        if(i==0)
            cout << "Marquage : ";

        if(M[i]>0)
            cout<<BOLDRED<<"M["<<i<<"]="<<M[i]<<RESET<<", ";
        if(M[i]<0)
            cout<<BOLDGREEN<<"M["<<i<<"]="<<M[i]<<RESET<<", ";
    }
    cout<<endl<<endl;
}

void ShutdownCallback(const std_msgs::msg::Byte::SharedPtr msg)
{
        rclcpp::shutdown();
}

int main(int argc, char **argv)
{
    /* *************************************************
    ///////////  | Debut du Petri plus bas |  //////////
     ************************************************* */


    rclcpp::init(argc, argv); 
    auto node = rclcpp::Node::make_shared("commande"); 

    auto pub_spawnShuttles = node->create_publisher<std_msgs::msg::Int32>("/commande_locale/nbNavettes",10);
    auto sub_shutdown = node->create_subscription<std_msgs::msg::Byte>("/commande_locale/shutdown", 10, ShutdownCallback);

    int nbRobot=atoi(argv[1]);

    Commande cmd(node,argv[0]);
    RobotsInterface robot(node,nbRobot);
    AigsInterface aiguillage(node);
    Capteurs capteur(node);

    rclcpp::Rate loop_rate(25); //fréquence de la boucle

    // On attend la fin de l'initialisation des robots
    while(!robot.RobotInitialise(1) || !robot.RobotInitialise(2))
    {
        rclcpp::spin_some(node); 
        loop_rate.sleep();
    }
    while(nbRobot==4 && (!robot.RobotInitialise(3) || !robot.RobotInitialise(4)))
    {
        rclcpp::spin_some(node); 
        loop_rate.sleep();
    }

    /* *************************************************
    // | Creation des Navettes | //
     ************************************************* */

    cmd.activateShuttleManagerDisplay();
    // cmd.activateAutoRunSimu();
    int nbNavettes=0;//Mettre 0 pour demander a l'utilisateur
    while(nbNavettes<1||nbNavettes>6)
    {
        cout << "Combien voulez vous de navettes ? [1..6]" << endl;
        cin >> nbNavettes;
        if(cin.fail())
        {
            cout << endl << " [Erreur mauvais choix ..]" << endl;
            cin.clear();
            cin.ignore(256,'\n');
        }
    }

    std_msgs::msg::Int32 msg_nbNavettes; 
    msg_nbNavettes.data=nbNavettes;
    pub_spawnShuttles->publish(msg_nbNavettes);


    cmd.Initialisation();
    for(int i=0;i<PlaceFin;i++) M[i]=0;
    /* *************************************************
    ////// | MARQUAGE INITIAL | ////////
    ************************************************* */
    M[0]=1;
    display();

    ///////////////////////////////////////////////////////////////////
    ///////////////////// | DEBUT INIT ETU | ///////////////////
    ///////////////////////////////////////////////////////////////////


    ///////////////////////////////////////////////////////////////////
    /////////////////////  |  FIN INIT ETU  |  ////////////////////
    ///////////////////////////////////////////////////////////////////

    while (rclcpp::ok()) 
    {
        // Seulement si la simulation est en cours
        if(cmd.getPlay()==true)
        {
            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            //////////////////////////////////////// | DEBUT PETRI  ETU | /////////////////////////////////////////
            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////

            if(M[0])
            {
            /*!
            * \b nom_transition: transition_test vide a supprimer ou modifier
            * \arg  courte description
            * \arg \b Precondition: M[0] && M[PlaceAmontBis] && CONDITIONS_debut
            * \arg \b Postcondition: M[PlaceAval]++; M[PlaceAvalBis]
            */
            M[0] --;

            //ACTION

            //M[PlaceAval] ++;
            display();
            }










            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            //////////////////////////////////// | Place de fin de Petri ETU | //////////////////////////////////////
            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////

            if(M[PlaceFin])
            {
                display();
                cout << endl << BOLDCYAN << " --[PETRI TERMINE]--" << RESET << endl;
                cmd.FinPetri();
                while(rclcpp::ok()) 
                {
                    rclcpp::spin_some(node); 
                    loop_rate.sleep();
                }
            }
        }

        rclcpp::spin_some(node); //permet aux fonction callback de ros dans les objets d'êtres appelées
        loop_rate.sleep(); //permet de synchroniser la boucle while. Il attend le temps qu'il reste pour faire le 25Hz (ou la fréquence indiquée dans le loop_rate)
    }

    return 0;
}
