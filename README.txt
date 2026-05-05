Utilisation de l’intelligence artificielle

Outil utilisé :
ChatGPT a été utilisé comme outil d’aide pour la réflexion, la correction et l’amélioration de certaines parties du projet.

Utilisation de l’IA :
L’IA a été utilisée pour obtenir des suggestions techniques sur la structure du projet, la logique de propagation, l’affichage de l’interface et l’organisation du code.

Modifications personnelles apportées :
Le contenu proposé n’a pas été repris directement sans réflexion. J’ai adapté le code selon les consignes du jeu du pissenlit, testé le comportement dans CLion avec SDL3, corrigé les erreurs de compilation et ajusté la logique pour respecter les règles.

Exemple d’amélioration :

Une partie plus complexe du projet concernait la logique de propagation des graines dans la fonction Spread.

Idée initiale personnelle :
J’ai d’abord implémenté une propagation basée sur toutes les cases non vides :

if (grid[r][c] != CellType::Empty)

Problème identifié :
Cette approche permettait aux graines de propager à leur tour, ce qui remplissait la grille trop rapidement et ne respectait pas les règles du jeu.

Après discussion et validation avec assistance IA, une amélioration a été proposée :

if (grid[r][c] == CellType::Dandelion)

Travail personnel :
J’ai ensuite intégré cette correction dans mon code, testé le comportement dans différentes situations et ajusté la logique pour m’assurer que seule la propagation des pissenlits était prise en compte.

Résultat :
La propagation est maintenant conforme aux règles :
- seules les fleurs de pissenlit produisent des graines
- les graines restent passives
- le jeu est équilibré et le vent peut gagner

---

(POO) :
J’ai également exploré une approche plus avancée avec polymorphisme :

const CellBehavior& behavior = GetCellBehavior(grid[r][c]);

if (behavior.CanSpread())
{
    // propagation
}

Cette idée m’a permis de mieux structurer le code et de remplacer une condition directe par un comportement dynamique.
J’ai adapté cette approche pour qu’elle reste compatible avec mon implémentation basée sur CellType.

---

Gestion du vent (Game.cpp - WindTurn)

Idée initiale personnelle :
Utiliser une direction aléatoire à chaque tour.

Problème identifié :
Cette approche ne garantissait pas le respect de la règle indiquant que chaque direction ne peut être utilisée qu’une seule fois.

Amélioration proposée avec assistance IA :
directions.erase(directions.begin() + index);

Travail personnel :
J’ai intégré cette solution en utilisant une liste de directions, puis j’ai adapté le code pour retirer chaque direction après utilisation et tester que le comportement correspondait bien aux règles.

Résultat :
- chaque direction est utilisée une seule fois
- le vent respecte les contraintes du jeu
- la logique est plus contrôlée


Conclusion :
L’assistance IA m’a aidé à identifier une meilleure direction, mais l’intégration, les tests et les ajustements ont été réalisés par moi-même afin d’obtenir une solution correcte et conforme aux consignes.