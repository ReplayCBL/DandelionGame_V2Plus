/*
PS
Schéma des couleurs :
- Gris : case vide
- Jaune : pissenlit planté par le joueur
- Vert : graine transportée par le vent
- Le vent n’est pas représenté graphiquement, il agit uniquement sur la propagation

(POO) :
Le projet utilise l’encapsulation, la composition, l’héritage et le polymorphisme.

- Encapsulation : les données de la grille sont privées dans la classe Board et manipulées avec des méthodes publiques comme PlaceDandelion, Spread et GetCell.
- Composition : la classe Game contient un objet Board afin de gérer l’état du jeu.
- Héritage : les classes EmptyBehavior, SeedBehavior et DandelionBehavior héritent de la classe abstraite CellBehavior.
- Polymorphisme : la méthode virtuelle CanSpread() permet à chaque type de comportement de définir s’il peut propager des graines ou non.

Info:
- DandelionBehavior retourne true, car un pissenlit peut propager des graines.
- SeedBehavior retourne false, car une graine ne propage pas d’autres graines.
- EmptyBehavior retourne false, car une case vide ne propage rien.

Cette organisation permet de garder une structure claire tout en respectant les règles du jeu.
*/

#include "Game.h"

int main()
{
    Game game;

    if (!game.Init())
    {
        return -1;
    }

    game.Run();

    return 0;
}