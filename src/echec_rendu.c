#include <stdio.h>
#include <stdlib.h>
#include <libTableauNoir.h>


typedef struct {int type; int couleur; Image image;} Piece;
typedef struct {Piece pl[8][8];} Plateau;
typedef struct {float x1; float y1; float x2; float y2;} Coordrec;
typedef struct 
{
    Plateau plateau; Coordrec position[8][8]; int xselec; int yselec; int piece_selectionnee;int piece_selectionnee_couleur;
    int etat_bouton_gauche_precedent; int tour_joueur; Piece piece[6][2]; Piece piece_vide;Image image_echec_et_mat;int jeu_termine_par_mat;
    int jeu_termine_par_pat; Image image_pat; int orientation_actuelle; int alternance; int pion_double_pas_ligne; int pion_double_pas_colonne; 
    int dernier_pion_double_pas_tour; int petit_rock_blanc_annule; int grand_rock_blanc_annule; int petit_rock_noir_annule; 
    int grand_rock_noir_annule; Image tours_jeu; Image promo; int piece_promo; Image blanc; Image noir; Image fond;
} Etat;


#define taille_case 60
#define type_roi 0
#define type_reine 1
#define type_fou 2
#define type_cavalier 3
#define type_tour 4
#define type_pion 5
#define type_vide 6
#define couleur_noir 0
#define couleur_blanche 1
#define couleur_aucune 2

Etat init();
Etat gererclic_avec_alternance(Etat etat);
Etat gererclic_sans_alternance(Etat etat);
int estPieceBlanche(int couleur_piece);
int estPieceNoir(int couleur_piece);
void dessineplateau(Etat etat);
void obtenirCaseClic(double sourisX, double sourisY, int orientation_actuelle, int *hors_ligne, int *hors_colonne);
int coord_souris_en_case(Etat etat, int sourisx, int sourisy, int *ligne, int *colonne);
int mouvementpion(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final, int *double_pas_effectue);
int mouvementtours(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final);
int mouvementfou(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final);
int mouvementcavalier(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final);
int mouvementreine(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final);
int mouvementroi(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final);
int chercher_position_roi(Etat *etat,int couleur_roi, int *ligne, int *colonne);
int estMouvementValidePourAttaque(Etat *etat_actuel, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final);
int estCaseAttaquee(Etat *etat, int ligne, int colonne, int couleur_attaquant);
int estRoiEnEchec(Etat *etat, int couleur_roi);
int estRoiEnEchecetMat(Etat *etat,int couleur_roi);
int estPat(Etat *etat, int couleur_joueur);


int main()
{
    creerTableau();
    tableauPleinEcran();
    fixerModeBufferisation(1);
    Etat etat=init();
    choisirCouleurFond(100, 100, 100);

    while(!fermetureDemandee())
    {  
        if (etat.jeu_termine_par_mat || etat.jeu_termine_par_pat)
        {
            dessineplateau(etat); 
            tamponner();

            EtatSourisClavier esc=lireEtatSourisClavier();
            
            if (esc.touchesClavier[40])
            {

                for(int i=0;i<6; ++i)
                {
                    libererImage(etat.piece[i][couleur_noir].image);
                    libererImage(etat.piece[i][couleur_blanche].image);
                } 

                libererImage(etat.piece_vide.image);
                libererImage(etat.image_echec_et_mat);
                libererImage(etat.fond);
                libererImage(etat.tours_jeu);
                libererImage(etat.promo);
                libererImage(etat.blanc);
                libererImage(etat.noir);
                libererImage(etat.image_pat);

                etat = init(); 
                choisirCouleurFond(100, 100, 100);
                tamponner();
            }
        }

        else
        {
            if (etat.alternance==1)
            {
            dessineplateau(etat);
            etat = gererclic_avec_alternance(etat);
            tamponner();
            }

            else
            {
            etat = gererclic_sans_alternance(etat);
            dessineplateau(etat);
            tamponner();
            } 
        }
    }

    for(int i=0;i<6; ++i)
    {
        libererImage(etat.piece[i][couleur_noir].image);
        libererImage(etat.piece[i][couleur_blanche].image);
    } 

    libererImage(etat.piece_vide.image);
    libererImage(etat.image_echec_et_mat);
    libererImage(etat.fond);
    libererImage(etat.tours_jeu);
    libererImage(etat.promo);
    libererImage(etat.blanc);
    libererImage(etat.noir);
    libererImage(etat.image_pat);

    return 0;
}

void dessineplateau(Etat etat)
{
    effacerTableau();

    for(int i=0; i<8;i=i+1)
    {
        for(int j=0; j<8;j=j+1)
        {
            if ((i+j)%2==0)
            {
                if (etat.alternance && etat.tour_joueur==couleur_noir && etat.xselec==7-i && etat.yselec==7-j)
                {
                    choisirTypeStylo(2,100,100,100);
                    choisirCouleurPinceau(100, 100, 100);
                    tracerRectangle(etat.position[i][j].x1, etat.position[i][j].y1, etat.position[i][j].x2, etat.position[i][j].y2); 
                }

                else if (((etat.alternance && etat.tour_joueur==couleur_blanche) || !etat.alternance) && etat.xselec==i && etat.yselec==j)
                {
                    choisirTypeStylo(2,100,100,100);
                    choisirCouleurPinceau(100, 100, 100);
                    tracerRectangle(etat.position[i][j].x1, etat.position[i][j].y1, etat.position[i][j].x2, etat.position[i][j].y2); 
                }

                else
                {
                    choisirTypeStylo(2,70,70,70);
                    choisirCouleurPinceau(70, 70, 70);
                    tracerRectangle(etat.position[i][j].x1, etat.position[i][j].y1, etat.position[i][j].x2, etat.position[i][j].y2); 
                }
            }

            else
            {
                if (etat.alternance && etat.tour_joueur==couleur_noir && etat.xselec==7-i && etat.yselec==7-j)
                {
                    choisirTypeStylo(2,100,100,100);
                    choisirCouleurPinceau(100, 100, 100);
                    tracerRectangle(etat.position[i][j].x1, etat.position[i][j].y1, etat.position[i][j].x2, etat.position[i][j].y2); 
                }

                else if (((etat.alternance && etat.tour_joueur==couleur_blanche) || !etat.alternance) && etat.xselec==i && etat.yselec==j)
                {
                    choisirTypeStylo(2,200,200,200);
                    choisirCouleurPinceau(200, 200, 200);
                    tracerRectangle(etat.position[i][j].x1, etat.position[i][j].y1, etat.position[i][j].x2, etat.position[i][j].y2); 
                }

                else
                {
                    choisirTypeStylo(2,255,255,255);
                    choisirCouleurPinceau(255, 255, 255);
                    tracerRectangle(etat.position[i][j].x1, etat.position[i][j].y1, etat.position[i][j].x2, etat.position[i][j].y2); 
                }
            }
        }
    }


    if (etat.alternance)
    {
        if (etat.tour_joueur==couleur_blanche)
        {
            for(int p=0;p<8;p++)
            {
                for(int t=0;t<8;t++)
                {
                    afficherImage(etat.plateau.pl[p][t].image,etat.position[p][t].x1+10, etat.position[p][t].y1-10);
                } 
            } 
        } 

        else
        {
            for(int p=0;p<8;p++)
            {
                for(int t=0;t<8;t++)
                {
                    afficherImage(etat.plateau.pl[p][t].image,etat.position[7-p][7-t].x1+10, etat.position[7-p][7-t].y1-10);
                } 
            } 
        } 
    }

    if (etat.alternance==0)
    {
        for(int r=0;r<8;r=r+1)
        {    
            for(int a=0; a<8; a=a+1)
            {   
                afficherImage(etat.plateau.pl[r][a].image,etat.position[r][a].x1+10,etat.position[r][a].y1-10);
            }
        }
    }

    if (etat.jeu_termine_par_mat == 1)
    {
        afficherImage(etat.image_echec_et_mat, -tn_largeur(etat.image_echec_et_mat)/2.0, tn_hauteur(etat.image_echec_et_mat)/2.0);
    } 

    if (etat.jeu_termine_par_pat == 1)
    {
        afficherImage(etat.image_pat, -tn_largeur(etat.image_pat)/2.0, tn_hauteur(etat.image_pat)/2.0);
    } 

    if (!etat.jeu_termine_par_mat || !etat.jeu_termine_par_pat)
    {
        afficherImage(etat.tours_jeu,-350-tn_largeur(etat.tours_jeu)/2.0,50+tn_hauteur(etat.tours_jeu)/2.0);

        if (etat.tour_joueur==couleur_blanche)
        {
            afficherImage(etat.blanc,-350-tn_largeur(etat.blanc)/2.0,tn_hauteur(etat.blanc)/2.0);
        }

        if (etat.tour_joueur==couleur_noir)
        {
            afficherImage(etat.noir,-350-tn_largeur(etat.noir)/2.0,tn_hauteur(etat.noir)/2.0);
        }

        if (etat.piece_promo)
        { 
            afficherImage(etat.promo, 320-tn_largeur(etat.promo)/2.0, tn_hauteur(etat.promo)/2.0);
        }
    } 
}

int estPieceBlanche(int couleur_piece)
{
    return (couleur_piece == couleur_blanche);
}

int estPieceNoir(int couleur_piece)
{
    return (couleur_piece == couleur_noir);
}

Etat init()
{
 Etat etat;
 etat.alternance = 0;
 etat.etat_bouton_gauche_precedent = 0;
 etat.piece_selectionnee = 0;
 etat.xselec = -1;
 etat.yselec = -1;
 etat.jeu_termine_par_mat = 0;
 etat.jeu_termine_par_pat = 0;
 etat.tour_joueur = couleur_blanche;
 etat.orientation_actuelle = couleur_blanche;
 etat.pion_double_pas_ligne = -1;
 etat.pion_double_pas_colonne = -1;
 etat.petit_rock_blanc_annule = 0;
 etat.grand_rock_blanc_annule = 0;
 etat.petit_rock_noir_annule = 0;
 etat.grand_rock_noir_annule = 0;
 etat.piece_promo = 0;
 Image im;
 EtatSourisClavier esc;
 im=chargerImage("data/image/FOND.png");
 im=rotozoomImage( im, 0, 800.0/tn_hauteur(im),600.0/tn_hauteur(im));
 afficherImage(im,-tn_largeur(im)/2.0,tn_hauteur(im)/2.0);
 etat.fond=im;
 tamponner();
 esc=lireEtatSourisClavier();
 Son accueil = chargerAudio("data/son/ecran_accueil.mp3");
 PisteAudio piste = jouerSon(accueil,-1);
 while(!(esc.touchesClavier[31]==1) && !(esc.touchesClavier[30]==1) && !fermetureDemandee())
 {
    esc=lireEtatSourisClavier();
    

    if (esc.touchesClavier[31])
    {
        etat.alternance=0;
        tamponner();
    }
 
    if(esc.touchesClavier[30])
    {
        etat.alternance=1;
        tamponner();
    }
 }   

 supprimerPiste (piste);

 for(int i=0;i<8;i++)
 {
    for(int j=0;j<8;j=j+1)
    {
        etat.position[i][j].x1=(-250+j*taille_case);
        etat.position[i][j].y1=(225-i*taille_case);
        etat.position[i][j].x2=(-250+(j+1)*taille_case);
        etat.position[i][j].y2=(225-(i+1)*taille_case);
    }
 }

 im=chargerImage("data/image/pionnoir.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_pion][couleur_noir]=(Piece){.type=type_pion, .couleur=couleur_noir, .image=im};
 
 im=chargerImage("data/image/tournoir.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_tour][couleur_noir]=(Piece){.type=type_tour, .couleur=couleur_noir, .image=im};

 im=chargerImage("data/image/cavaliernoir.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_cavalier][couleur_noir]=(Piece){.type=type_cavalier, .couleur=couleur_noir, .image=im};

 im=chargerImage("data/image/founoir.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_fou][couleur_noir]=(Piece){.type=type_fou, .couleur=couleur_noir, .image=im};

 im=chargerImage("data/image/reinenoir.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_reine][couleur_noir]=(Piece){.type=type_reine, .couleur=couleur_noir, .image=im};

 im=chargerImage("data/image/roinoir.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_roi][couleur_noir]=(Piece){.type=type_roi, .couleur=couleur_noir, .image=im};

 im=chargerImage("data/image/pionblanc.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_pion][couleur_blanche]=(Piece){.type=type_pion, .couleur=couleur_blanche, .image=im};

 im=chargerImage("data/image/tourblanche.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_tour][couleur_blanche]=(Piece){.type=type_tour, .couleur=couleur_blanche, .image=im};

 im=chargerImage("data/image/cavalierblanc.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_cavalier][couleur_blanche]=(Piece){.type=type_cavalier, .couleur=couleur_blanche, .image=im};

 im=chargerImage("data/image/foublanc.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_fou][couleur_blanche]=(Piece){.type=type_fou, .couleur=couleur_blanche, .image=im};

 im=chargerImage("data/image/reineblanche.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_reine][couleur_blanche]=(Piece){.type=type_reine, .couleur=couleur_blanche, .image=im};

 im=chargerImage("data/image/roiblanc.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece[type_roi][couleur_blanche]=(Piece){.type=type_roi, .couleur=couleur_blanche, .image=im};

 im=chargerImage("data/image/imaget.png");
 im=rotozoomImage( im, 0, 40.0/tn_hauteur(im),40.0/tn_hauteur(im));
 etat.piece_vide=(Piece){.type=type_vide, .couleur=couleur_aucune, .image=im};

 for(int q=0;q<8;q=q+1)
 {
     etat.plateau.pl[1][q]=etat.piece[type_pion][couleur_noir];
 } 

 etat.plateau.pl[0][0]=etat.piece[type_tour][couleur_noir];
 etat.plateau.pl[0][7]=etat.piece[type_tour][couleur_noir];

 etat.plateau.pl[0][1]=etat.piece[type_cavalier][couleur_noir];
 etat.plateau.pl[0][6]=etat.piece[type_cavalier][couleur_noir];

 etat.plateau.pl[0][2]=etat.piece[type_fou][couleur_noir];
 etat.plateau.pl[0][5]=etat.piece[type_fou][couleur_noir];

 etat.plateau.pl[0][3]=etat.piece[type_reine][couleur_noir];

 etat.plateau.pl[0][4]=etat.piece[type_roi][couleur_noir];

 for(int q=0;q<8;q=q+1)
 {
    etat.plateau.pl[6][q]=etat.piece[type_pion][couleur_blanche];
 } 

 etat.plateau.pl[7][0]=etat.piece[type_tour][couleur_blanche];
 etat.plateau.pl[7][7]=etat.piece[type_tour][couleur_blanche];

 etat.plateau.pl[7][1]=etat.piece[type_cavalier][couleur_blanche];
 etat.plateau.pl[7][6]=etat.piece[type_cavalier][couleur_blanche];

 etat.plateau.pl[7][2]=etat.piece[type_fou][couleur_blanche];
 etat.plateau.pl[7][5]=etat.piece[type_fou][couleur_blanche];

 etat.plateau.pl[7][3]=etat.piece[type_reine][couleur_blanche];
 
 etat.plateau.pl[7][4]=etat.piece[type_roi][couleur_blanche];

 for(int p=2;p<6;p=p+1)
 {
     for(int q=0;q<8;q=q+1)
     {
         etat.plateau.pl[p][q]=etat.piece_vide;
     } 
 }
 
 
 Image im_tours_jeu=chargerImage("data/image/tour_joueur.png");
 im_tours_jeu=rotozoomImage( im_tours_jeu, 0, 100.0/tn_hauteur(im_tours_jeu),100.0/tn_hauteur(im_tours_jeu));
 etat.tours_jeu=im_tours_jeu;

 Image im_tours_jeu_blanc=chargerImage("data/image/blanc.png");
 im_tours_jeu_blanc=rotozoomImage( im_tours_jeu_blanc, 0, 100.0/tn_hauteur(im_tours_jeu_blanc),100.0/tn_hauteur(im_tours_jeu_blanc));
 etat.blanc=im_tours_jeu_blanc;

 Image im_tours_jeu_noir=chargerImage("data/image/noir.png");
 im_tours_jeu_noir=rotozoomImage( im_tours_jeu_noir, 0, 100.0/tn_hauteur(im_tours_jeu_noir),100.0/tn_hauteur(im_tours_jeu_noir));
 etat.noir=im_tours_jeu_noir;

 Image im_promo=chargerImage("data/image/promo.png");
 im_promo=rotozoomImage( im_promo, 0, 180.0/tn_hauteur(im_promo),180.0/tn_hauteur(im_promo));
 etat.promo=im_promo;

 Image im_mat=chargerImage("data/image/echec_et_mat.png");
 im_mat=rotozoomImage(im_mat,0,800.0/tn_hauteur(im_mat),600.0/tn_hauteur(im_mat));
 etat.image_echec_et_mat=im_mat;

 Image im_pat=chargerImage("data/image/pat.png");
 im_pat=rotozoomImage(im_pat,0,800.0/tn_hauteur(im_pat),600.0/tn_hauteur(im_pat));
 etat.image_pat=im_pat;

 return etat;
}

void obtenirCaseClic(double sourisX, double sourisY, int orientation_actuelle, int *hors_ligne, int *hors_colonne)
{
    double plateau_min_x=-250;
    double plateau_max_x= -250+8*taille_case;
    double plateau_min_y= 225-8*taille_case;
    double plateau_max_y= 225;

    if (sourisX<plateau_min_x || sourisX>plateau_max_x || sourisY<plateau_min_y || sourisY>plateau_max_y)
    {
        *hors_ligne=-1;
        *hors_colonne=-1;
        return ;
    }
    
    double relative_x=sourisX+250;
    double relative_y=225-sourisY;

    int reel_ligne=(int)(relative_y/taille_case);
    int reel_colonne=(int)(relative_x/taille_case);

    if (orientation_actuelle==couleur_blanche)
    {
        *hors_ligne=reel_ligne;
        *hors_colonne=reel_colonne;
    } 
    
    else
    {
        *hors_ligne=7-reel_ligne;
        *hors_colonne=7-reel_colonne;
    } 
}   

int coord_souris_en_case(Etat etat, int sourisx, int sourisy, int *ligne, int *colonne)
{
    for(int i=0; i<8; i++)
    {
        for(int j=0; j<8;j++)
        {
            if(sourisx >= etat.position[i][j].x1 && sourisx <= etat.position[i][j].x2 && sourisy <= etat.position[i][j].y1 && sourisy >= etat.position[i][j].y2)
            {
                *ligne=i;
                *colonne=j;
                return 1;
            } 
        } 
    } 
    return 0;
}

Etat gererclic_avec_alternance(Etat etat)
{
    EtatSourisClavier esc = lireEtatSourisClavier();

    if(etat.jeu_termine_par_mat==1)
    {
        return etat;
    } 

    if (esc.sourisBoutonGauche == 1 && etat.etat_bouton_gauche_precedent == 0)
    {
        int clic_ligne, clic_colonne;

        obtenirCaseClic(esc.sourisX, esc.sourisY,etat.orientation_actuelle, &clic_ligne, &clic_colonne);

        if (clic_ligne!=-1 && clic_colonne!=-1)
        {
            if (etat.piece_selectionnee == 1)
            {
                int mouvement_reussi = 0;

                Piece piece_depard=etat.plateau.pl[etat.xselec][etat.yselec];
                Piece piece_destination = etat.plateau.pl[clic_ligne][clic_colonne];

                if (etat.xselec== clic_ligne && etat.yselec==clic_colonne)
                {  
                    etat.piece_selectionnee = 0;
                    etat.xselec = -1;
                    etat.yselec = -1;
                    etat.etat_bouton_gauche_precedent=esc.sourisBoutonGauche;
                    return etat;
                }  
                
                if (piece_destination.type != type_vide && piece_depard.couleur==piece_destination.couleur)
                { 
                    etat.xselec = clic_ligne;
                    etat.yselec = clic_colonne;
                    etat.etat_bouton_gauche_precedent=esc.sourisBoutonGauche;
                    return etat;
                }
                
                if ((etat.tour_joueur==couleur_blanche && !estPieceBlanche(piece_depard.couleur)) || 
                (etat.tour_joueur==couleur_noir && !estPieceNoir(piece_depard.couleur)))
                {
                    etat.piece_selectionnee=0;
                    etat.xselec=-1;
                    etat.yselec=-1;
                    etat.etat_bouton_gauche_precedent=esc.sourisBoutonGauche;
                    return etat;
                } 

                Etat etat_test_legalite_coup=etat;
                int double_pas=0;

                Piece temp_piece_depard=etat_test_legalite_coup.plateau.pl[etat.xselec][etat.yselec];

                etat_test_legalite_coup.plateau.pl[clic_ligne][clic_colonne]= temp_piece_depard;
                etat_test_legalite_coup.plateau.pl[etat.xselec][etat.yselec]=etat.piece_vide;    

                
                Etat etat_simul=etat;

                switch(piece_depard.type)
                 {
                    case type_pion: mouvement_reussi = mouvementpion(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne, &double_pas); break;
                    case type_tour: mouvement_reussi = mouvementtours(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    case type_fou: mouvement_reussi = mouvementfou(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    case type_cavalier: mouvement_reussi = mouvementcavalier(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    case type_reine: mouvement_reussi = mouvementreine(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    case type_roi: mouvement_reussi = mouvementroi(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    default: mouvement_reussi = 0; break;
                }
                
                if (estRoiEnEchec(&etat_simul, etat.tour_joueur))
                {
                    Son son_interdit= chargerAudio("data/son/erreur.mp3");
                    jouerSon(son_interdit,0);
                }  
                
                if (mouvement_reussi && !estRoiEnEchec(&etat_simul, etat.tour_joueur))
                {

                    switch(piece_depard.type)
                    {
                        case type_pion: mouvementpion(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne, &double_pas); break;
                        case type_tour: mouvementtours(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                        case type_fou: mouvementfou(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                        case type_cavalier: mouvementcavalier(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                        case type_reine: mouvementreine(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                        case type_roi: mouvementroi(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    }

                    etat.tour_joueur=(etat.tour_joueur==couleur_blanche) ? couleur_noir : couleur_blanche;
                    etat.orientation_actuelle=(etat.orientation_actuelle == couleur_blanche) ? couleur_noir : couleur_blanche;

                    if (!double_pas)
                    { 
                        etat.pion_double_pas_ligne=-1;
                        etat.pion_double_pas_colonne=-1;
                    } 

                    int couleur_roi_adverse=etat.tour_joueur;

                    if (estPat(&etat,etat.tour_joueur))
                    {
                        etat.jeu_termine_par_pat=1;
                        Son Gameover = chargerAudio("data/son/Gameover.mp3");
                        PisteAudio piste = jouerSon(Gameover,0);
                        volumePiste(piste,0.2);
                    } 

                    if (!estRoiEnEchec(&etat, couleur_roi_adverse))
                    { 
                        Son monson = chargerAudio("data/son/coup.mp3");
                        jouerSon(monson,0);
                    }

                    if (estRoiEnEchec(&etat, couleur_roi_adverse))
                    { 
                        if (estRoiEnEchecetMat(&etat,couleur_roi_adverse))
                        {
                            etat.jeu_termine_par_mat=1;
                            Son Gameover = chargerAudio("data/son/Gameover.mp3");
                            PisteAudio piste = jouerSon(Gameover,0);
                            volumePiste(piste,0.2);
                        } 

                        else
                        {
                            Son son_interdit=chargerAudio("data/son/echec.mp3");
                            jouerSon(son_interdit,0);
                        } 
                    } 
                } 
                
                etat.piece_selectionnee=0;
                etat.xselec = -1;
                etat.yselec = -1;
            } 

            else 
            {
                Piece piece_clique = etat.plateau.pl[clic_ligne][clic_colonne];

                if (piece_clique.type != type_vide)
                { 
                    if ((etat.tour_joueur == couleur_blanche && estPieceBlanche(piece_clique.couleur)) || (etat.tour_joueur==couleur_noir && estPieceNoir(piece_clique.couleur)))
                    {
                        etat.piece_selectionnee=1;
                        etat.piece_promo=0;
                        etat.xselec=clic_ligne;
                        etat.yselec=clic_colonne;
                        etat.piece_selectionnee_couleur=piece_clique.couleur;

                        if (piece_clique.type==type_pion && clic_ligne==1 && piece_clique.couleur==couleur_blanche)
                        {
                            etat.piece_promo=1;
                        }

                        if (piece_clique.type==type_pion && clic_ligne==6 && piece_clique.couleur==couleur_noir)
                        {
                            etat.piece_promo=1;
                        }
                    } 
                } 
            } 
        } 
    } 
    etat.etat_bouton_gauche_precedent = esc.sourisBoutonGauche;
    return etat;
}

Etat gererclic_sans_alternance(Etat etat)
{
    EtatSourisClavier esc = lireEtatSourisClavier();

    if(etat.jeu_termine_par_mat==1)
    {
        return etat;
    } 

    if (esc.sourisBoutonGauche == 1 && etat.etat_bouton_gauche_precedent == 0)
    {
        int clic_ligne, clic_colonne;

        if (coord_souris_en_case(etat, esc.sourisX, esc.sourisY, &clic_ligne, &clic_colonne))
        {
            if (etat.piece_selectionnee == 1)
            {
                int double_pas=0;

                Piece piece_depard=etat.plateau.pl[etat.xselec][etat.yselec];
                Piece piece_destination = etat.plateau.pl[clic_ligne][clic_colonne];

                if ((etat.tour_joueur == couleur_blanche && !estPieceBlanche(piece_depard.couleur)) || (etat.tour_joueur == couleur_noir && !estPieceNoir(piece_depard.couleur)))
                {
                    etat.piece_selectionnee = 0;
                    etat.xselec = -1;
                    etat.yselec = -1;
                    etat.etat_bouton_gauche_precedent=esc.sourisBoutonGauche;
                    return etat;
                }  
                
                if (piece_destination.type != type_vide && ((estPieceBlanche(piece_depard.couleur) && estPieceBlanche(piece_destination.couleur)) || (estPieceNoir(piece_depard.couleur) && estPieceNoir(piece_destination.couleur))))
                {
                    if (etat.xselec==clic_ligne && etat.yselec == clic_colonne)
                    { 
                        etat.piece_selectionnee = 0;
                        etat.xselec = -1;
                        etat.yselec = -1;
                    }
                    else
                    {
                        etat.xselec=clic_ligne;
                        etat.yselec=clic_colonne;
                    } 
                    etat.etat_bouton_gauche_precedent=esc.sourisBoutonGauche;
                    return etat;
                } 

                
                Etat etat_simul=etat;
                int mouvement_simule_reussi=0;
                Piece piece_a_bouger_simulee=etat_simul.plateau.pl[etat.xselec][etat.yselec];
                
                switch(piece_a_bouger_simulee.type)
                {
                    case type_pion: mouvement_simule_reussi = mouvementpion(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne, &double_pas); break;
                    case type_tour: mouvement_simule_reussi = mouvementtours(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    case type_fou: mouvement_simule_reussi = mouvementfou(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    case type_cavalier: mouvement_simule_reussi = mouvementcavalier(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    case type_reine: mouvement_simule_reussi = mouvementreine(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    case type_roi: mouvement_simule_reussi = mouvementroi(&etat_simul, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                    default: mouvement_simule_reussi = 0; break;
                }

                if (mouvement_simule_reussi)
                {

                    if (estRoiEnEchec(&etat_simul,etat.tour_joueur))
                    {
                        Son son_interdit = chargerAudio("data/son/erreur.mp3");
                        jouerSon(son_interdit,0);
                        etat.piece_selectionnee=0;
                        etat.xselec=-1;
                        etat.yselec=-1;
                        etat.etat_bouton_gauche_precedent=esc.sourisBoutonGauche;
                        return etat;
                    }

                    else
                    {
                        int mouvement_reussi_reel=0;

                        switch(piece_depard.type)
                        {
                            case type_pion: mouvement_reussi_reel = mouvementpion(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne, &double_pas); break;
                            case type_tour: mouvement_reussi_reel = mouvementtours(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                            case type_fou: mouvement_reussi_reel = mouvementfou(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                            case type_cavalier: mouvement_reussi_reel = mouvementcavalier(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                            case type_reine: mouvement_reussi_reel = mouvementreine(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                            case type_roi: mouvement_reussi_reel = mouvementroi(&etat, etat.xselec, etat.yselec, clic_ligne, clic_colonne); break;
                            default: mouvement_reussi_reel = 0; break;
                        }

                        if (mouvement_reussi_reel)
                        {

                            etat.tour_joueur=(etat.tour_joueur==couleur_blanche) ? couleur_noir : couleur_blanche;
                            int couleur_roi_adverse=etat.tour_joueur;

                            if (!estRoiEnEchec(&etat, couleur_roi_adverse))
                            { 
                                Son monson = chargerAudio("data/son/coup.mp3");
                                jouerSon(monson,0);
                            }

                            if (!double_pas)
                            { 
                                etat.pion_double_pas_ligne=-1;
                                etat.pion_double_pas_colonne=-1;
                            } 

                            if (estPat(&etat,etat.tour_joueur))
                            {
                                etat.jeu_termine_par_pat=1;
                                Son Gameover = chargerAudio("data/son/Gameover.mp3");
                                PisteAudio piste = jouerSon(Gameover,0);
                                volumePiste(piste,0.2);
                            } 

                            if (estRoiEnEchec(&etat, couleur_roi_adverse))
                            { 
                                if (estRoiEnEchecetMat(&etat,couleur_roi_adverse))
                                {
                                    etat.jeu_termine_par_mat=1;
                                    Son Gameover = chargerAudio("data/son/Gameover.mp3");
                                    PisteAudio piste = jouerSon(Gameover,0);
                                    volumePiste(piste,0.2);
                                } 

                                else
                                {
                                    Son echec=chargerAudio("data/son/echec.mp3");
                                    jouerSon(echec,0);
                                } 
                            }
                        }
                    }    
                } 

                etat.piece_selectionnee=0;
                etat.xselec = -1;
                etat.yselec = -1;
            } 
            else 
            {
                if (etat.plateau.pl[clic_ligne][clic_colonne].type != type_vide)
                {
                    Piece piece_clique=etat.plateau.pl[clic_ligne][clic_colonne];

                    if ((etat.tour_joueur == couleur_blanche && estPieceBlanche(piece_clique.couleur)) ||(etat.tour_joueur==couleur_noir && estPieceNoir(piece_clique.couleur)))
                    {
                        etat.piece_selectionnee=1;
                        etat.piece_promo=0;
                        etat.xselec=clic_ligne;
                        etat.yselec=clic_colonne;

                        if (piece_clique.type==type_pion && clic_ligne==1 && piece_clique.couleur==couleur_blanche)
                        {
                            etat.piece_promo=1;
                        }

                        if (piece_clique.type==type_pion && clic_ligne==6 && piece_clique.couleur==couleur_noir)
                        {
                            etat.piece_promo=1;
                        }
                    } 
                } 
            } 
        } 
    } 
    etat.etat_bouton_gauche_precedent = esc.sourisBoutonGauche;
    return etat;
}

int mouvementpion(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final, int *double_pas_effectue)
{
    Piece piece_a_deplacer = etat->plateau.pl[ligne_ini][colonne_ini];

    if (double_pas_effectue)
    {
        *double_pas_effectue=0;
    }

    int mouvement_effectue=0;

    if (estPieceBlanche(piece_a_deplacer.couleur))
    {

        if ((ligne_ini==6) && (ligne_ini-2==ligne_final) && (colonne_final==colonne_ini) && (etat->plateau.pl[ligne_final][colonne_final].type==type_vide) && (etat->plateau.pl[ligne_ini-1][colonne_ini].type==type_vide))
        { 
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;   
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;  
            mouvement_effectue=1; 
            etat->pion_double_pas_ligne=ligne_final;
            etat->pion_double_pas_colonne=colonne_final;
            etat->dernier_pion_double_pas_tour=etat->tour_joueur;

            if(double_pas_effectue)
            {
                *double_pas_effectue=1;
            } 
        } 

        else if ((ligne_final==ligne_ini-1) && (abs(colonne_final-colonne_ini)==1) && (etat->pion_double_pas_ligne==ligne_ini) 
        && (etat->pion_double_pas_colonne==colonne_final) && (etat->dernier_pion_double_pas_tour==etat->tour_joueur-1)
        && (estPieceNoir(etat->plateau.pl[ligne_ini][colonne_final].couleur)))
        {
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;
            etat->plateau.pl[ligne_ini][colonne_final]=etat->piece_vide;
            mouvement_effectue=1;
        } 

        else if ((ligne_ini-1==ligne_final) && (colonne_ini==colonne_final) && (etat->plateau.pl[ligne_final][colonne_final].type==type_vide))
        { 
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;   
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;  
            mouvement_effectue=1; 
        } 

        else if ((ligne_ini-1==ligne_final) && (colonne_ini-1==colonne_final) && (etat->plateau.pl[ligne_final][colonne_final].type!=type_vide))
        { 
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;   
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;  
            mouvement_effectue=1; 
        } 

        else if ((ligne_ini-1==ligne_final) && (colonne_ini+1==colonne_final) && (etat->plateau.pl[ligne_final][colonne_final].type!=type_vide))
        { 
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;   
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;      
            mouvement_effectue=1; 
        } 

        if (mouvement_effectue && ligne_final==0)
        {
            int touche_clique=0;
            EtatSourisClavier esc;
           
            while(!touche_clique)
            {
                esc=lireEtatSourisClavier();
            if (esc.touchesClavier[30])
            {
            etat->plateau.pl[ligne_final][colonne_final]=etat->piece[type_reine][couleur_blanche];
            touche_clique=1;
            }
            else if (esc.touchesClavier[32])
            {
            etat->plateau.pl[ligne_final][colonne_final]=etat->piece[type_cavalier][couleur_blanche];
            touche_clique=1;
            }
            else if (esc.touchesClavier[31])
            {
            etat->plateau.pl[ligne_final][colonne_final]=etat->piece[type_fou][couleur_blanche];
            touche_clique=1;
            }
            else if (esc.touchesClavier[33])
            {
            etat->plateau.pl[ligne_final][colonne_final]=etat->piece[type_tour][couleur_blanche];
            touche_clique=1;
            }
            }
        } 
    } 

    if (estPieceNoir(piece_a_deplacer.couleur))
    {
        if ((ligne_ini==1) && (ligne_ini+2==ligne_final) && (colonne_ini==colonne_final) && (etat->plateau.pl[ligne_final][colonne_final].type==type_vide) && (etat->plateau.pl[ligne_final-1][colonne_final].type==type_vide))
        { 
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;   
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;  
            mouvement_effectue=1; 
            etat->pion_double_pas_ligne=ligne_final;
            etat->pion_double_pas_colonne=colonne_final;
            etat->dernier_pion_double_pas_tour=etat->tour_joueur;

            if(double_pas_effectue)
            {
                *double_pas_effectue=1;
            } 
        } 

        else if ((ligne_final==ligne_ini+1) && (abs(colonne_final-colonne_ini)==1) && (etat->pion_double_pas_ligne==ligne_ini) 
        && (etat->pion_double_pas_colonne==colonne_final) && (etat->dernier_pion_double_pas_tour==etat->tour_joueur+1)
        && (estPieceBlanche(etat->plateau.pl[ligne_ini][colonne_final].couleur)))
        {
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;
            etat->plateau.pl[ligne_ini][colonne_final]=etat->piece_vide;
            mouvement_effectue=1;
        } 

        else if ((ligne_ini+1==ligne_final) && (colonne_ini==colonne_final) && (etat->plateau.pl[ligne_final][colonne_final].type==type_vide))
        { 
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;   
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;
            mouvement_effectue=1; 
        } 

        else if ((ligne_ini+1==ligne_final) && (colonne_ini+1==colonne_final) && (etat->plateau.pl[ligne_final][colonne_final].type!=type_vide))
        { 
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;   
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;   
            mouvement_effectue=1; 
        } 

        else if ((ligne_ini+1==ligne_final) && (colonne_ini-1==colonne_final) && (etat->plateau.pl[ligne_final][colonne_final].type!=type_vide))
        { 
            etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;   
            etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;   
            mouvement_effectue=1; 
        } 

        if (mouvement_effectue && ligne_final==7)
        {
            int touche_clique=0;
            EtatSourisClavier esc;
            while(!touche_clique)
            {
            esc=lireEtatSourisClavier();

            if (esc.touchesClavier[30])
            {
            etat->plateau.pl[ligne_final][colonne_final]=etat->piece[type_reine][couleur_noir];
            touche_clique=1;
            }
            else if (esc.touchesClavier[32])
            {
            etat->plateau.pl[ligne_final][colonne_final]=etat->piece[type_cavalier][couleur_noir];
            touche_clique=1;
            }
            else if (esc.touchesClavier[31])
            {
            etat->plateau.pl[ligne_final][colonne_final]=etat->piece[type_fou][couleur_noir];
            touche_clique=1;
            }
            else if (esc.touchesClavier[33])
            {
            etat->plateau.pl[ligne_final][colonne_final]=etat->piece[type_tour][couleur_noir];
            touche_clique=1;
            }
        }
        } 
    } 

    return mouvement_effectue;
}

int mouvementtours(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final)
{
    Piece piece_a_deplacer = etat->plateau.pl[ligne_ini][colonne_ini];

    int mouvement_effectue=0;

    int horizontal=(ligne_ini==ligne_final);
    int vertical=(colonne_ini==colonne_final);

    if (!horizontal && !vertical)
    {
        return 0;
    } 

    if (horizontal)
    {
        int step = colonne_final>colonne_ini ? 1 : -1;
        for(int j=colonne_ini+step; j!= colonne_final; j= step+j)
        {
            if (etat->plateau.pl[ligne_ini][j].type!=type_vide)
            {
                return 0;
            } 
        }
    }

    else 
    {
        int step = ligne_final>ligne_ini ? 1 : -1;

        for(int i=ligne_ini+step; i!=ligne_final; i=step+i)
        {
            if (etat->plateau.pl[i][colonne_ini].type!=type_vide)
            {
                return 0;
            } 
        } 
    }    
    
    if ((estPieceBlanche(piece_a_deplacer.couleur) && (estPieceBlanche(etat->plateau.pl[ligne_final][colonne_final].couleur)))
    ||(estPieceNoir(piece_a_deplacer.couleur) && (estPieceNoir(etat->plateau.pl[ligne_final][colonne_final].couleur))))
    {
        return 0;
    }

    if (ligne_ini==0 && colonne_ini==0 && piece_a_deplacer.couleur==couleur_noir)
    {
        etat->grand_rock_noir_annule=1;
    }

    else if (ligne_ini==0 && colonne_ini==7 && piece_a_deplacer.couleur==couleur_noir)
    {
        etat->petit_rock_noir_annule=1;
    }

    if (ligne_ini==7 && colonne_ini==0 && piece_a_deplacer.couleur==couleur_blanche)
    {
        etat->grand_rock_blanc_annule=1;
    }

    else if (ligne_ini==7 && colonne_ini==7 && piece_a_deplacer.couleur==couleur_blanche)
    {
        etat->petit_rock_blanc_annule=1;
    }
    
    etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;
    etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;

    mouvement_effectue = 1;

    return mouvement_effectue;
}

int mouvementfou(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final)
{
    Piece piece_a_deplacer = etat->plateau.pl[ligne_ini][colonne_ini];

    int mouvement_effectue=0;
    int step_colonne = colonne_final>colonne_ini ? 1 : -1;
    int step_ligne = ligne_final>ligne_ini ? 1 : -1;
    int colonne_actu= colonne_ini+step_colonne;
    int ligne_actu= ligne_ini+step_ligne;
    
    if (abs(ligne_final-ligne_ini)!=abs(colonne_final-colonne_ini))
    {
        return 0;
    } 
    
    while ((ligne_actu!=ligne_final) && (colonne_actu!=colonne_final))
    {
        if (etat->plateau.pl[ligne_actu][colonne_actu].type!=type_vide)
        {
            return 0;
        } 

        ligne_actu=ligne_actu+step_ligne;
        colonne_actu=colonne_actu+step_colonne;
    } 

    if (etat->plateau.pl[ligne_final][colonne_final].type!=type_vide)
    {
        if ((estPieceBlanche(piece_a_deplacer.couleur) && (estPieceBlanche(etat->plateau.pl[ligne_final][colonne_final].couleur)))
        ||(estPieceNoir(piece_a_deplacer.couleur) && (estPieceNoir(etat->plateau.pl[ligne_final][colonne_final].couleur))))
        {
            return 0;
        }
    } 

    etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;
    etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;

    mouvement_effectue = 1;

    return mouvement_effectue;
}

int mouvementcavalier(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final)
{
    Piece piece_a_deplacer = etat->plateau.pl[ligne_ini][colonne_ini];

    int mouvement_effectue=0;
    int diff_ligne=abs(ligne_final-ligne_ini);
    int diff_colonne=abs(colonne_final-colonne_ini);
    
    if (!((diff_ligne==2 && diff_colonne==1) || (diff_ligne==1 && diff_colonne==2)))
    {
        return 0;
    } 
    

    if (etat->plateau.pl[ligne_final][colonne_final].type!=type_vide)
    {
        if ((estPieceBlanche(piece_a_deplacer.couleur) && (estPieceBlanche(etat->plateau.pl[ligne_final][colonne_final].couleur))) 
        || (estPieceNoir(piece_a_deplacer.couleur) && (estPieceNoir(etat->plateau.pl[ligne_final][colonne_final].couleur))))
        {
            return 0;
        }
    } 

    etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;
    etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;

    mouvement_effectue = 1;

    return mouvement_effectue;
}

int mouvementreine(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final)
{
    Piece piece_a_deplacer = etat->plateau.pl[ligne_ini][colonne_ini];

    int mouvement_effectue=0;
    int step_colonne = colonne_final>colonne_ini ? 1 : -1;
    int step_ligne = ligne_final>ligne_ini ? 1 : -1;
    int colonne_actu= colonne_ini+step_colonne;
    int ligne_actu= ligne_ini+step_ligne;
    int horizontal=(ligne_ini==ligne_final);
    int vertical=(colonne_ini==colonne_final);
    
    if ((abs(ligne_final-ligne_ini)!=abs(colonne_final-colonne_ini)) && (!horizontal && !vertical))
    {
        return 0;
    } 
    
    if(abs(ligne_final-ligne_ini)==abs(colonne_final-colonne_ini))
    {    
        while ((ligne_actu!=ligne_final) && (colonne_actu!=colonne_final))
        {
            if (etat->plateau.pl[ligne_actu][colonne_actu].type!=type_vide)
            {
                return 0;
            } 

            ligne_actu=ligne_actu+step_ligne;
            colonne_actu=colonne_actu+step_colonne;
        } 

        if (etat->plateau.pl[ligne_final][colonne_final].type!=type_vide)
        {
            if ((estPieceBlanche(piece_a_deplacer.couleur) && (estPieceBlanche(etat->plateau.pl[ligne_final][colonne_final].couleur))) 
            ||(estPieceNoir(piece_a_deplacer.couleur) && (estPieceNoir(etat->plateau.pl[ligne_final][colonne_final].couleur))))
            {
                return 0;
            }
        } 
    } 

    if (horizontal || vertical)
    {
        if (horizontal)
        {
            int step = colonne_final>colonne_ini ? 1 : -1;
            for(int j=colonne_ini+step; j!= colonne_final; j= step+j)
            {
                if (etat->plateau.pl[ligne_ini][j].type!=type_vide)
                {
                    return 0;
                } 
            }
        }

        if (vertical) 
        {
            int step = ligne_final>ligne_ini ? 1 : -1;

            for(int i=ligne_ini+step; i!=ligne_final; i=step+i)
            {
                if (etat->plateau.pl[i][colonne_ini].type!=type_vide)
                {
                    return 0;
                } 
            } 
        } 
        
        if ((estPieceBlanche(piece_a_deplacer.couleur) && (estPieceBlanche(etat->plateau.pl[ligne_final][colonne_final].couleur))) 
        || (estPieceNoir(piece_a_deplacer.couleur) && (estPieceNoir(etat->plateau.pl[ligne_final][colonne_final].couleur))))
        {
            return 0;
        }
    } 


    etat->plateau.pl[ligne_final][colonne_final]=piece_a_deplacer;
    etat->plateau.pl[ligne_ini][colonne_ini]=etat->piece_vide;

    mouvement_effectue = 1;

    return mouvement_effectue;
}

int mouvementroi(Etat *etat, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final)
{
    Piece piece_a_deplacer = etat->plateau.pl[ligne_ini][colonne_ini];
    int diff_ligne = abs(ligne_final - ligne_ini);
    int diff_colonne = abs(colonne_final - colonne_ini);

    if (piece_a_deplacer.type != type_roi) {
        return 0;
    }

    if (etat->petit_rock_blanc_annule == 0 && 
        estPieceBlanche(piece_a_deplacer.couleur) &&
        ligne_ini == ligne_final && 
        colonne_final == colonne_ini + 2 && 
        colonne_ini + 3 < 8) 
        { 
        if (etat->plateau.pl[ligne_ini][colonne_ini + 1].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini + 2].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini + 3].type == type_tour &&
            estPieceBlanche(etat->plateau.pl[ligne_ini][colonne_ini + 3].couleur)) 
            {

            if (!estCaseAttaquee(etat, ligne_ini, colonne_ini, couleur_noir) &&
                !estCaseAttaquee(etat, ligne_ini, colonne_ini + 1, couleur_noir) &&
                !estCaseAttaquee(etat, ligne_ini, colonne_ini + 2, couleur_noir)) 
            {
                etat->plateau.pl[ligne_final][colonne_final] = piece_a_deplacer;
                etat->plateau.pl[ligne_final][colonne_final - 1] = etat->plateau.pl[ligne_ini][colonne_ini + 3];
                etat->plateau.pl[ligne_ini][colonne_ini] = etat->piece_vide;
                etat->plateau.pl[ligne_ini][colonne_ini + 3] = etat->piece_vide;
                
                etat->petit_rock_blanc_annule = 1;
                return 1;
            }
        }
    }

    if (etat->grand_rock_blanc_annule == 0 && 
        estPieceBlanche(piece_a_deplacer.couleur) &&
        ligne_ini == ligne_final && 
        colonne_final == colonne_ini - 2 && 
        colonne_ini - 4 >= 0) 
        {
        if (etat->plateau.pl[ligne_ini][colonne_ini - 1].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini - 2].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini - 3].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini - 4].type == type_tour &&
            estPieceBlanche(etat->plateau.pl[ligne_ini][colonne_ini - 4].couleur)) 
            {
            if (!estCaseAttaquee(etat, ligne_ini, colonne_ini, couleur_noir) &&
                !estCaseAttaquee(etat, ligne_ini, colonne_ini - 1, couleur_noir) &&
                !estCaseAttaquee(etat, ligne_ini, colonne_ini - 2, couleur_noir)) 
            {
                etat->plateau.pl[ligne_final][colonne_final] = piece_a_deplacer;
                etat->plateau.pl[ligne_final][colonne_final + 1] = etat->plateau.pl[ligne_ini][colonne_ini - 4];
                etat->plateau.pl[ligne_ini][colonne_ini] = etat->piece_vide;
                etat->plateau.pl[ligne_ini][colonne_ini - 4] = etat->piece_vide;
                
                etat->grand_rock_blanc_annule = 1;
                return 1;
            }
        }
    }

    if (etat->petit_rock_noir_annule == 0 && 
        estPieceNoir(piece_a_deplacer.couleur) &&
        ligne_ini == ligne_final && 
        colonne_final == colonne_ini + 2 && 
        colonne_ini + 3 < 8) 
        {
        if (etat->plateau.pl[ligne_ini][colonne_ini + 1].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini + 2].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini + 3].type == type_tour &&
            estPieceNoir(etat->plateau.pl[ligne_ini][colonne_ini + 3].couleur)) {
            
            
            if (!estCaseAttaquee(etat, ligne_ini, colonne_ini, couleur_blanche) &&
                !estCaseAttaquee(etat, ligne_ini, colonne_ini + 1, couleur_blanche) &&
                !estCaseAttaquee(etat, ligne_ini, colonne_ini + 2, couleur_blanche)) 
                {
                etat->plateau.pl[ligne_final][colonne_final] = piece_a_deplacer;
                etat->plateau.pl[ligne_final][colonne_final - 1] = etat->plateau.pl[ligne_ini][colonne_ini + 3];
                etat->plateau.pl[ligne_ini][colonne_ini] = etat->piece_vide;
                etat->plateau.pl[ligne_ini][colonne_ini + 3] = etat->piece_vide;
                
                etat->petit_rock_noir_annule = 1; 
                return 1;
            }
        }
    }

    if (etat->grand_rock_noir_annule == 0 && 
        estPieceNoir(piece_a_deplacer.couleur) &&
        ligne_ini == ligne_final &&
        colonne_final == colonne_ini - 2 && 
        colonne_ini - 4 >= 0) { 
        
        
        if (etat->plateau.pl[ligne_ini][colonne_ini - 1].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini - 2].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini - 3].type == type_vide &&
            etat->plateau.pl[ligne_ini][colonne_ini - 4].type == type_tour &&
            estPieceNoir(etat->plateau.pl[ligne_ini][colonne_ini - 4].couleur)) 
            {
            if (!estCaseAttaquee(etat, ligne_ini, colonne_ini, couleur_blanche) &&
                !estCaseAttaquee(etat, ligne_ini, colonne_ini - 1, couleur_blanche) &&
                !estCaseAttaquee(etat, ligne_ini, colonne_ini - 2, couleur_blanche)) {
                
                etat->plateau.pl[ligne_final][colonne_final] = piece_a_deplacer;
                etat->plateau.pl[ligne_final][colonne_final + 1] = etat->plateau.pl[ligne_ini][colonne_ini - 4];
                etat->plateau.pl[ligne_ini][colonne_ini] = etat->piece_vide;
                etat->plateau.pl[ligne_ini][colonne_ini - 4] = etat->piece_vide;
                
                etat->grand_rock_noir_annule = 1; 
                return 1;
            }
        }
    }

    if (diff_ligne > 1 || diff_colonne > 1 || (diff_ligne == 0 && diff_colonne == 0)) {
        return 0;
    }

    if (etat->plateau.pl[ligne_final][colonne_final].type != type_vide) 
    {
        if ((estPieceBlanche(piece_a_deplacer.couleur) && estPieceBlanche(etat->plateau.pl[ligne_final][colonne_final].couleur)) ||
            (estPieceNoir(piece_a_deplacer.couleur) && estPieceNoir(etat->plateau.pl[ligne_final][colonne_final].couleur))) 
        {
            return 0;
        }
    }

    etat->plateau.pl[ligne_final][colonne_final] = piece_a_deplacer;
    etat->plateau.pl[ligne_ini][colonne_ini] = etat->piece_vide;

    if (estPieceBlanche(piece_a_deplacer.couleur)) {
        etat->petit_rock_blanc_annule = 1;
        etat->grand_rock_blanc_annule = 1;

    } 
    
    else 
    {
        etat->petit_rock_noir_annule = 1;
        etat->grand_rock_noir_annule = 1;
    }

    return 1;
}

int chercher_position_roi(Etat *etat,int couleur_roi, int *ligne, int *colonne)
{
    for(int i=0;i<8;i++)
    {
        for( int j=0;j<8;j++)
        { 
            Piece p = etat->plateau.pl[i][j];
            if (p.type == type_roi && p.couleur == couleur_roi)
            {
                *ligne=i;
                *colonne=j;
                return 1;
            }
        }      
    } 
    
    return 0;
} 

int estMouvementValidePourAttaque(Etat *etat_actuel, int ligne_ini, int colonne_ini, int ligne_final, int colonne_final)
{
    Etat etat_simulation=*etat_actuel;
    Piece piece_a_verifier=etat_simulation.plateau.pl[ligne_ini][colonne_ini];
    int mouvement_valide=0;
    
    if (piece_a_verifier.type==type_vide)
    {
        return 0;
    } 

    switch (piece_a_verifier.type)
    {
        case type_pion: mouvement_valide=mouvementpion(&etat_simulation, ligne_ini, colonne_ini, ligne_final, colonne_final, NULL); break;
        case type_tour: mouvement_valide=mouvementtours(&etat_simulation, ligne_ini, colonne_ini, ligne_final, colonne_final); break;
        case type_cavalier: mouvement_valide=mouvementcavalier(&etat_simulation, ligne_ini, colonne_ini, ligne_final, colonne_final); break;
        case type_fou: mouvement_valide=mouvementfou(&etat_simulation, ligne_ini, colonne_ini, ligne_final, colonne_final); break;
        case type_reine: mouvement_valide=mouvementreine(&etat_simulation, ligne_ini, colonne_ini, ligne_final, colonne_final); break;
        case type_roi: mouvement_valide=mouvementroi(&etat_simulation, ligne_ini, colonne_ini, ligne_final, colonne_final); break;
        default: mouvement_valide=0; break;
    } 
    
    return mouvement_valide;
}

int estCaseAttaquee(Etat *etat, int ligne, int colonne, int couleur_attaquant)
{
    for(int i=0;i<8;i++)
    {
        for( int j=0;j<8;j++)
        { 
            Piece p = etat->plateau.pl[i][j];
            if (p.type != type_vide && p.couleur == couleur_attaquant)
            {
                Etat etat_temp_pour_attaque=*etat;
                etat_temp_pour_attaque.tour_joueur=couleur_attaquant;

                if(estMouvementValidePourAttaque(&etat_temp_pour_attaque,i,j,ligne,colonne))
                {
                    return 1;
                } 
            }
        }      
    } 

    return 0;
}

int estRoiEnEchec(Etat *etat, int couleur_roi)
{
    int ligne_roi, colonne_roi;
    int couleur_adverse=(couleur_roi == couleur_blanche) ? couleur_noir : couleur_blanche;
    if (!chercher_position_roi(etat,couleur_roi, &ligne_roi, &colonne_roi))
    {
        return 0;
    } 
    
    return estCaseAttaquee(etat, ligne_roi, colonne_roi, couleur_adverse);
}

int estRoiEnEchecetMat(Etat *etat, int couleur_roi)
{
    if (!estRoiEnEchec(etat, couleur_roi))
    {
        return 0;
    } 

    for (int ligne_depart=0;ligne_depart<8;ligne_depart++)
    {
        for(int colonne_depart=0;colonne_depart<8;colonne_depart++)
        {
            Piece piece_a_bouger=etat->plateau.pl[ligne_depart][colonne_depart];
            
            if (piece_a_bouger.type != type_vide && piece_a_bouger.couleur==couleur_roi)
            {
                for(int ligne_dest=0;ligne_dest<8;ligne_dest++)
                {
                    for(int colonne_dest=0;colonne_dest<8;colonne_dest++)
                    {
                        Etat etat_simulation=*etat;
                        int mouvement_possible_pour_sauver=0;
                        etat_simulation.tour_joueur=piece_a_bouger.couleur;

                        switch(piece_a_bouger.type)
                        {
                            case type_pion: mouvement_possible_pour_sauver = mouvementpion(&etat_simulation, ligne_depart ,colonne_depart, ligne_dest, colonne_dest, NULL); break;
                            case type_tour: mouvement_possible_pour_sauver = mouvementtours(&etat_simulation, ligne_depart ,colonne_depart, ligne_dest, colonne_dest); break;
                            case type_cavalier: mouvement_possible_pour_sauver = mouvementcavalier(&etat_simulation, ligne_depart ,colonne_depart, ligne_dest, colonne_dest); break;
                            case type_fou: mouvement_possible_pour_sauver = mouvementfou(&etat_simulation, ligne_depart ,colonne_depart, ligne_dest, colonne_dest); break;
                            case type_reine: mouvement_possible_pour_sauver = mouvementreine(&etat_simulation, ligne_depart, colonne_depart, ligne_dest, colonne_dest); break;
                            case type_roi: mouvement_possible_pour_sauver = mouvementroi(&etat_simulation, ligne_depart, colonne_depart, ligne_dest, colonne_dest); break;
                            default: mouvement_possible_pour_sauver = 0; break;
                        }

                        if (mouvement_possible_pour_sauver)
                        {
                            if (!estRoiEnEchec(&etat_simulation,couleur_roi))
                            {
                                return 0;
                            } 
                        } 
                    } 
                } 
            } 
        } 
    } 

    return 1;
} 

int estPat(Etat *etat, int couleur_joueur) 
{
    if (estRoiEnEchec(etat, couleur_joueur)) 
    {
        return 0;
    }

    for (int ligne_depart = 0; ligne_depart < 8; ligne_depart++) 
    {
        for (int colonne_depart = 0; colonne_depart < 8; colonne_depart++) 
        {
            Piece piece = etat->plateau.pl[ligne_depart][colonne_depart];
            
            if (piece.type == type_vide || piece.couleur != couleur_joueur) 
            {
                continue;
            }

            
            for (int ligne_dest = 0; ligne_dest < 8; ligne_dest++) 
            {
                for (int colonne_dest = 0; colonne_dest < 8; colonne_dest++) 
                {
                    Etat simulation = *etat;
                    int mouvement_possible = 0;

                    switch (piece.type) 
                    {
                        case type_pion:
                            mouvement_possible = mouvementpion(&simulation, ligne_depart, colonne_depart, ligne_dest, colonne_dest, NULL);
                            break;
                        case type_tour:
                            mouvement_possible = mouvementtours(&simulation, ligne_depart, colonne_depart, ligne_dest, colonne_dest);
                            break;
                        case type_fou:
                            mouvement_possible = mouvementfou(&simulation, ligne_depart, colonne_depart, ligne_dest, colonne_dest);
                            break;
                        case type_cavalier:
                            mouvement_possible = mouvementcavalier(&simulation, ligne_depart, colonne_depart, ligne_dest, colonne_dest);
                            break;
                        case type_reine:
                            mouvement_possible = mouvementreine(&simulation, ligne_depart, colonne_depart, ligne_dest, colonne_dest);
                            break;
                        case type_roi:
                            mouvement_possible = mouvementroi(&simulation, ligne_depart, colonne_depart, ligne_dest, colonne_dest);
                            break;
                        default:
                            mouvement_possible = 0;
                            break;
                    }

                    
                    if (mouvement_possible && !estRoiEnEchec(&simulation, couleur_joueur)) 
                    {
                        return 0;
                    }
                }
            }
        }
    }

    return 1; 
}