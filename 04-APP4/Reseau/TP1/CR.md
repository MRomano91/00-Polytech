# Compte rendu de TP : TP1 Architechture Réseau APP4 IIM

## Partie 1. Découverte : un premier réseau Peer-to-Peer
### Tâche 1 : 
**Consigne :** Placer deux postes PC-PT : `PC0` && `PC1`

**Résultat :**

![alt text](img/Tache1.1.png)

### Tâche 2 : 
**Consigne :** Reliez les deux postes avec un câble droit (Copper Straight-Through), en choisissant l’interface FastEthernet sur chaque poste

**Résultat :**

![alt text](img/Tache1.2.png)

Les points aux extrémités sont de couleurs rouges et tournés vers le bas. Cela signifie que le lien est **inactif**.

### Question 1 :
**Consigne :** D’après votre observation, un câble droit permet-il de relier directement deux ordinateurs entre
eux ? Justifiez.

**Réponse :** En partant de postulat que le cable droit est précédant est inactif, on peut en conclure que non, un simple lien droit n'est pas efficasse pour relier deux ordinateurs.

**Justification :** Un cable droit relie chaque broche a la meme broche de l'autre coté (1-1, 2-2, ... ). Entre deux PC, l'émission (1-2) d'un PC arrive donc sur les broches (1-2) de l'autre PC, qui sont aussi des broches d'émission. Les deux machines émettent sur la meme paire, donc personne n'écoute : aucun signal n'est reçu.

### Tâche 3 :
**Consigne :** Remplacez le câble droit par un câble croisé (Copper Cross-Over ).

**Résultat :**

![alt text](img/Tache1.3.png)

Les points aux extrémités sont devenus verts, la connexion est donc fonctionnelle. C'est cohérent car le cable croisé inverse l'emission et l'écoute. L'émission de `PC0` tombe alors sur la réception de `PC1` et inversement.


### Question 2 :
**Consigne :** En vous appuyant sur une recherche personnelle (vous citerez vos sources), complétez le tableau suivant :

|                                |                         Cable droit                        |            Cable croisé            |
|--------------------------------|------------------------------------------------------------|------------------------------------|
| Brochage RJ45                  | Même standard aux deux bouts (T568B/T568B, ou T568A/T568A) | T568A à un bout et T568B à l'autre |
| Équipements reliés typiquement | Équipements de types différents                            | Équipements de même type           |
| Exemple de cas d’usage         | Brancher un PC sur un switch                               | Relier directement deux PC         |

**Sources :** [*FS.com*](https://www.fs.com/fr/blog/patch-cable-vs-crossover-cable-what-is-the-difference-1458.html)

### Question 3 :
**Consigne :** Packet Tracer propose également une connexion « automatique » (éclair jaune) qui choisit le câble
adapté. Pourquoi est-il malgré tout recommandé, en tant qu’apprenti(e) ingénieur(e) réseau, de
savoir choisir soi-même le bon câble plutôt que de toujours utiliser ce mode automatique ?

**Réponse :** C'est un bon moyen d'apprendre et de retenir les bonnes pratiques, car dans la vie réelles ce serait à nous de faire le choix du matériel, il n'y a pas de *"mode auto"* en physique.

## Partie 2. Les composants d’un réseau
### Tâche 3 : 
**Consigne :** Dans la boîte à composants (End Devices), glissez-déposez les équipements suivants dans l’espace de travail : une tablette (TabletPC-PT), un assistant personnel (PDA-PT), un ordinateur portable (Laptop-PT) , un PC (PC-PT) et une imprimante (Printer-PT).

**Résultat :** 

![alt text](img/Tache2.4.png)

### Question 3 :
**Consigne :** Comment appelle-t-on catégoriquement l’ensemble de ces équipements par rapport aux composants d’un réseau (host, équipement intermédiaire, ou support) ? Justifiez pour chacun.

**Réponse :** Ce sont tous des Hôtes :
- Tablette (TabletPC-PT) : Elle a une interface réseau, souvent Wi-Fi, et une adresse IP. Elle émet et reçoit des données pour l'utilisateur, par exemple pour naviguer ou charger une page web. Elle ne relaie pas le trafic d'autres équipements.
- PDA (PDA-PT) : C'est un terminal mobile avec une carte réseau sans fil. Il est client sur le réseau et consomme des services.
- Ordinateur portable (Laptop-PT) : Il a une adresse IP et se connecte en filaire ou en Wi-Fi. Il est source et destination de données, et il exécute des applications clientes ou serveurs.
- PC (PC-PT) : Il a une carte Ethernet, une adresse IP, et il envoie des requêtes ou y répond.
- Imprimante (Printer-PT) : Elle est connectée au réseau avec sa propre adresse IP. Elle est destination des travaux d'impression et peut renvoyer son état. Elle n'achemine rien pour les autres.

### Tâche 5 :
**Consigne :** Ajoutez un Hub-PT à votre schéma. Reliez-y chacun des cinq équipements précédents en *Connections → Automatically choose connection type*. 

**Résultat :** 

![alt text](img/Tache2.5.png)

### Question 5
**Consigne :** Deux de vos cinq équipements ne peuvent pas être reliés en filaire au hub. Lesquels, et pourquoi ? Comment pourrait-on néanmoins les intégrer au réseau ?

**Réponse :** La tablette (TabletPC-PT) et le PDA (PDA-PT) ne peuvent pas être reliés en filaire à un hub.

**Pourquoi**: Ces deux équipements n'ont pas de port Ethernet (RJ45). Ils ont seulement une carte Wi-Fi, donc on ne peut pas y brancher de câble. Le PC, le portable et l'imprimante ont tous un port Ethernet, donc eux peuvent être branchés au hub.

**Comment les intégrer au réseau** : On ajoute un point d'accès Wi-Fi (Access Point) qu'on relie au hub avec un câble. La tablette et le PDA se connectent ensuite à ce point d'accès en Wi-Fi, avec le même SSID. On leur donne aussi une adresse IP dans le même réseau que les autres équipements.

### Tâche 6 :
**Consigne :** Sélectionnez votre PC, ouvrez sa fenêtre de configuration et éteignez-le.

**Résultat :** 

![alt text](img/Tache2.6.png)

### Question 6 :
**Consigne :** Que se passe-t-il au niveau du lien reliant ce PC au hub lorsqu’il est éteint ? Que faut-il faire
pour rétablir la connectivité ?

**Réponse :** Quand le PC est éteint, le lien entre le PC et le hub passe à l'état down. Dans Packet Tracer, le triangle devient rouge et pointe vers le bas. La carte réseau n'est plus alimentée, donc elle n'envoie plus de signal et le hub ne détecte plus rien sur ce port. Le PC ne peut plus communiquer avec le réseau.

**Pour rétablir la connectivité :**
- Cliquer sur le PC, aller dans l'onglet Physical.
- Cliquer sur le bouton d'alimentation pour rallumer le PC.
- Après quelques secondes le lien repasse à l'état actif (triangle vert), et la communication fonctionne de nouveau.

## Partie 3. Adressage et première architecture Switch
### Tâche 7 :
**Consigne :** Sur le PC, configurez l’adresse IP 192.168.1.1 en laissant le masque calculé automatiquement. Faites de même sur l’imprimante avec l’adresse 192.168.1.2. 

**Résultat :** 

![alt text](img/Tache3.7.png)

### Question 7 : 
**Consigne :** Quel est le rôle d’une adresse IP dans une communication réseau ? À quelle couche du modèle OSI et à quelle couche du modèle TCP/IP cette adresse est-elle gérée ?

**Réponse :** Une adresse IP identifie un équipement sur un réseau et indique où il se trouve. Elle permet d'acheminer les données d'un hôte source jusqu'à un hôte destinataire, même s'ils sont sur des réseaux différents. Elle contient une partie « réseau » et une partie « hôte », ce qui permet aux routeurs de savoir vers quel réseau envoyer les paquets.

**Couche concernée :**
- Modèle OSI : couche 3, la couche Réseau.
- Modèle TCP/IP : la couche Internet.

### Question 8 : 
**Consigne :** Quelle est la valeur du masque calculé automatiquement pour l’adresse 192.168.1.1 ? À combien
d’hôtes maximum ce réseau permet-il de s’adresser ?

**Valeur du masque calculé :** `255.255.255.0`

**Réponse :**

Le masque 255.255.255.0 correspond à 24 bits pour la partie réseau, donc il reste 8 bits pour la partie hôte.

Nombre d'adresses : $2^{8}$ = 256$.

On retire 2 adresses réservées : l'adresse du réseau (`192.168.1.0`) et l'adresse de broadcast (`192.168.1.255`)

Donc le nombre maximum d'hôtes est : $256 − 2 = 254$, soit de `192.168.1.1` à `192.168.1.254`.

### Tâche 8 :
**Consigne :** Construisez l’architecture suivante : deux PC (PC1, PC2), chacun relié à un switch 2960 (Switch02, Switch03), eux-mêmes reliés à un troisième switch central (Switch01). Configurez PC1 en 192.168.10.1/24 et PC2 en 192.168.10.2/24.

**Résultat :** 

![alt text](img/Tache3.8.png)

### Question 9 :
**Consigne :** Qu’est-ce qu’un switch (commutateur) en réseau informatique ? À quelle couche du modèle OSI fonctionne-t-il principalement ?

**Réponse :** Un switch (commutateur) est un équipement intermédiaire qui relie plusieurs machines d'un même réseau local. Contrairement à un hub, il n'envoie pas les données à tout le monde : il les envoie seulement au port du destinataire. Pour cela, il garde en mémoire une table d'adresses MAC qui associe chaque adresse à un port. Il fonctionne principalement à la couche 2 (Liaison de données) du modèle OSI.

### Question 10 :
**Consigne :** Quelle est la fonction principale d’un switch dans un réseau local (LAN) ? Le trouve-t-on plutôt dans un LAN ou dans un WAN ?

**Réponse :** La fonction principale d'un switch est de relier les équipements d'un réseau local et de leur permettre de communiquer entre eux. Il envoie chaque trame uniquement au port du destinataire, grâce à sa table d'adresses MAC, ce qui évite d'encombrer le réseau. On le trouve plutôt dans un LAN, car il sert à connecter des machines proches les unes des autres (salle, bâtiment, entreprise). Dans un WAN, ce sont surtout des routeurs qui relient les différents réseaux entre eux.

### Tâche 9 :
**Consigne :** Renommez chaque switch via son interface en ligne de commande

**Résultat :** 

![alt text](img/Tache3.9.png)

### Question 11 :
**Consigne :** À quoi sert la CLI (Command-Line Interface) dans Packet Tracer, et plus généralement sur un équipement réseau réel ? Quel est l’intérêt de la maîtriser plutôt que de se limiter à l’interface graphique ?

**Réponse :** La CLI est l'interface en ligne de commande d'un équipement réseau. Elle sert à le configurer (adresses IP, interfaces, routage…) et à vérifier son état, dans Packet Tracer comme sur du matériel réel (via câble console ou SSH). La maîtriser est utile parce que beaucoup d'équipements réels n'ont pas d'interface graphique complète. Elle est aussi plus rapide, permet de copier une configuration d'un équipement à l'autre, et sert à diagnostiquer les pannes avec des commandes comme `show` et `ping`.

### Tâche 10 :
**Consigne :** Testez la connectivité entre PC1 et PC2 avec l’outil Add Simple PDU.

**Résultat :** 

![alt text](img/Tache3.10.png)

## Partie 4. Étude de cas : une plateforme de jeu vidéo en réseau
### Tâche 11 :
**Consigne :** Créez le réseau de la Figure 2 : trois stations reliées à un Hub-PT, avec des câbles droits en cuivre.

**Résultat :** 

![alt text](img/Tache4.11.png)

### Tâche 12 :
**Consigne :** Configurez chaque poste avec l’adresse IP et le masque indiqués sur la Figure 2 (config →
Interface → FastEthernet)

**Résultat :** 

![alt text](img/Tache4.12.png)

### Tâche 13 :
**Consigne :** À l’aide de l’outil PDU simple (couche 3, ICMP/Ping), testez la transmission d’un message
de Station A vers Station B. **(a)** Suivez le processus dans le panneau de simulation (bas-droite). Que se passe-t-il ? **(b)** Localisez le problème en inspectant chaque événement et chaque couche concernée. Corrigez-le, puis testez à nouveau.

**Résultat :** 

![alt text](img/Tache4.13.1.png)
![alt text](img/Tache4.13.21.png)
![alt text](img/Tache4.13.3.png)
![alt text](img/Tache4.13.4.png)
![alt text](img/Tache4.13.5.png)
![alt text](img/Tache4.13.6.png)
![alt text](img/Tache4.13.7.png)

**(a)** Le ping part de la station A et arrive au hub. Celui-ci ne fait aucun tri : il le retransmet sur tous ses autres ports. La station B reçoit donc la requête, et le serveur aussi. B répond alors par un Echo Reply, que le hub renvoie à son tour vers la station A, et là encore le serveur en reçoit une copie.

**(b)** Le ping entre les deux PC réussit, ce qui prouve que la communication entre A et B fonctionne. Le problème est que le serveur reçoit lui aussi une copie de chaque trame alors qu'elles ne lui sont pas destinées, car le hub rediffuse tout ce qu'il reçoit à tous les équipements connectés.

### Question 12 :
**Consigne :** Quelle était la cause du problème rencontré à la tâche précédente ? À quelle couche du modèle OSI se situe-t-elle ?

**Réponse :** Le ping entre les deux stations ne pose pas de problème en soi, puisqu'elles sont sur le même réseau local (192.168.1.0/24). Le souci est que le serveur reçoit aussi les trames, alors qu'elles ne lui sont pas adressées. Cela vient du hub, un équipement de couche 1 (physique) du modèle OSI. Il se contente de répéter les signaux électriques sur tous ses ports sans lire les adresses MAC ni IP. Le serveur rejette ensuite la trame en couche 2, car la MAC destination n'est pas la sienne.


### Tâche 14 :
**Consigne :** Simulez les messages de mise à jour du jeu à l’aide d’une PDU complexe envoyée par tous les clients vers le serveur, et du serveur vers tous les clients : application Ping, fréquence 1 seconde.
Que se passe-t-il ? Capturez et commentez.

**Résultat :** 

![alt text](img/Tache4.14.png)

**Commentaires :** On remarque que les trame qui partent en même temps entrent en collision (prévisible), puis sont perdus. On observe 3 échecs de communication : 
- entre les 2 stations et le serveur
- du serveur vers la station B. 
Le ping du serveur vers la station A réussit, car il est parti en différé (après les autres), le serveur est donc seul à émettre à ce moment là.


### Tâche 15 :
**Consigne :** Remplacez le Hub par un Switch 2960. Refaites la même simulation.

**Résultat :** 

![alt text](img/Tache4.15.png)

**Commentaires :** Auccun conflicts, tout fonctionne coretement.

### Qestion 13 :
**Consigne :** Expliquez la différence de comportement des réseaux en vous appuyant sur le fonctionnement interne de chaque équipement.

**Réponse :** Le hub est un équipement de couche 1, ce qui signifie qu'il ne lit aucune adresse et se contente de répéter le signal électrique reçu sur tous ses autres ports. Le switch, lui, travaille en couche 2 : il lit l'adresse MAC source de chaque trame pour remplir sa table MAC, puis lit la MAC destination pour envoyer la trame uniquement sur le port concerné, en la mettant en mémoire tampon si besoin. Avec le hub, le serveur reçoit donc tout le trafic et les renvois simultanément, ce qui provoque des collisions, alors qu'avec le switch chaque port est une liaison dédiée, évitant ainsi les collisions et le trafic inutile.

### Tâche 16 :
**Consigne :** Recréer le réseau du schéma

**Résultat :** 

![alt text](img/Tache4.16.png)

### Tâche 17 :
**Consigne :** Tester la fonctionnalité du réseau

**Résultat :** 

![alt text](img/Tache4.17.png)

### Tâche 18 :
**Consigne :** Envoyez une PDU de diffusion en utilisant l’adresse 255.255.255.255 depuis n’importe quel
client.

**Résultat :** 

![alt text](img/Tache4.18.png)

### Question 14 :
**Consigne :** Qu’est-ce qu’une adresse de diffusion (broadcast) ? Quels équipements de votre réseau reçoivent ce message, et pourquoi ?

**Réponse :** Une adresse de diffusion (broadcast) désigne tous les équipements d'un même réseau à la fois. Dans ce réseau, les 4 PC et le serveur la reçoivent, et les trois switchs la retransmettent, car ils inondent toute trame de broadcast sur tous leurs ports (sauf celui d'entrée). Cela vient du fait qu'il n'y a ni routeur ni VLAN : l'ensemble forme un seul domaine de diffusion.

### Tâche 19 :
**Consigne :** Divisez votre réseau en trois sous-réseaux distincts en ré-attribuant les adresses IP des postes selon le plan d’adressage ci-dessous (topologie inchangée)

**Réseau :** 

![alt text](img/Tache4.19.1.png)

**Tests :**

![alt text](img/Tache4.19.2.png)

### Question 15 :
**Consigne :** Combien de bits ont été empruntés à la partie « hôte » de l’adresse pour créer ces sous-réseaux de /26 ? Combien d’hôtes utilisables chaque sous-réseau offre-t-il, et pourquoi ce nombre est-il inférieur à 26 ?

**Calcul :**
1. **Masque de départ** : le réseau 192.168.1.0 est en /24, soit 24 bits réseau et 8 bits hôte.
2. **Bits empruntés** : 26 − 24 = **2 bits**, pris sur la partie hôte.
3. **Sous-réseaux possibles** : 2² = **4** sous-réseaux, dont 3 utilisés dans le TP.
4. **Bits hôte restants** : 32 − 26 = **6 bits**.
5. **Adresses par sous-réseau** : 2⁶ = **64** adresses.
6. **Hôtes utilisables** : 64 − 2 = **62** hôtes, car on retire l'adresse réseau (.0) et l'adresse de diffusion (.63).
7. **Vérification du masque** : 11000000 en binaire donne 128 + 64 = 192, soit 255.255.255.192.

**Réponses**
Pour passer de /24 à /26, on emprunte **2 bits** à la partie hôte, ce qui donne 4 sous-réseaux possibles et laisse 6 bits hôte. Chaque sous-réseau offre donc **62 hôtes utilisables** : on perd 2 adresses sur les 64 (la première pour le réseau, la dernière pour la diffusion), et on ne peut les attribuer à aucun équipement.

### Question 16 :
**Consigne :** La connectivité entre les postes de sous-réseaux différents fonctionne-t-elle toujours à ce stade (avec un simple switch au centre) ? Justifiez par le rôle des couches 2 et 3.

**Réponse :** Non, les postes de sous-réseaux différents ne peuvent plus communiquer entre eux (Cf *Tache 19*). Un switch travaille en couche 2 : il communique les trames selon les adresses MAC et ignore les adresses IP. Il ne sait donc pas envoyer un paquet d'un sous-réseau IP vers un autre. Avant l'envoie, un poste compare l'IP de destination à son propre masque en couche 3 : si c'est hors de la plage de son sous-réseau il doit passer par une passerelle, et comme il n'y en a pas le ping échoue.

### Tâche 20 :
**Consigne :** Remplacez le switch central par un routeur. Attribuez une adresse à chacune de ses interfaces (une par sous-réseau connecté), sans oublier de cocher « on » pour activer chaque interface.

**Résultat :** 

![alt text](img/Tache4.20.png)

### Tâche 21:
**Consigne :** Créez les entrées de passerelle par défaut nécessaires sur chaque ordinateur (config → Settings) en utilisant l’adresse de l’interface du routeur correspondante.

**Résultat :**

![alt text](img/Tache4.21.png)