# Jellyfish — Le corps en mouvement

## Projet final — DSN230 : Prototypage pour le design UX Automne 2026

**Membre de l’équipe:** Kerene Audrey Tazo Tsapah, Rachel Silencieux, Keren Hidalgo, Sofia Lyra Ribeiro


## 1. Présentation du projet


*Jellyfish* est un projet de vêtements interactifs inspiré par la forme et les mouvements des méduses. Il consiste à concevoir une jupe composée de tissus légers et translucides, de tentacules textiles et de lumières DEL qui réagissent aux mouvements du corps.
Le projet explore la rencontre entre le textile, la lumière, le mouvement et l’électronique. L’objectif est de créer un vêtement qui ne soit pas seulement décoratif, mais qui transforme les gestes de la personne qui le porte en une expérience visuelle.


## 2. Intention de design


L’intention du projet est de donner une forme visible au mouvement du corps en s’inspirant de la fluidité des méduses dans l’eau.
Les méduses se déplacent de manière douce, ondulante et parfois imprévisible. Nous souhaitons traduire cette impression à travers des animations lumineuses qui évoluent selon les mouvements de la personne.
Le projet cherche ainsi à créer une relation entre le corps et la lumière : le vêtement devient une extension du mouvement, et chaque geste peut modifier son apparence.


## 3. Expérience proposée


La jupe est conçue pour être portée et expérimentée en mouvement. Les comportements lumineux envisagés sont les suivants :
	**Au repos :**  une lumière bleue douce évoque le calme et la profondeur de l’eau.
	**Mouvements lents :**  des pulsations turquoise évoquent le mouvement naturel d’une méduse.
	**Mouvements rapides :**  une animation lumineuse plus brillante crée une impression d’énergie et d’ondulation.

L’objectif est que la personne puisse influencer directement l’apparence de la jupe par ses mouvements.


## 4. Fonctionnement du système


Le système repose sur une interaction physique entre la personne et le vêtement.

Mouvement du corps -> Accéléromètre -> Circuit Playground Express -> DEL lumineuses
	
 
	**Entrée :** l’accéléromètre intégré au Circuit Playground Express détecte les accélérations et les changements de mouvement.
	**Traitement :** un programme développé avec MakeCode ou Arduino analyse les données du capteur et détermine quelle animation lumineuse déclencher.
	**Sortie :** les DEL produisent différentes couleurs, intensités et animations selon le mouvement détecté.

Le Circuit Playground Express constitue le cœur du système. Une bande de DEL adressables pourra être ajoutée pour étendre les effets lumineux sur la jupe.


## 5. Matériaux


La forme du vêtement s’inspire de la silhouette d’une méduse : une jupe volumineuse rappelle son corps, tandis que de longues bandes de tissu suspendues évoquent ses tentacules.

Les matériaux envisagés sont :
	- Tutu de ballerine
	- Bande DEL adressable pour créer des effets lumineux.
	- Circuit Playground Express pour détecter les mouvements et contrôler les lumières.
	- Des fils de connexion, des connecteurs et, si nécessaire, un convertisseur de niveau logique.
	- Une alimentation adaptée aux besoins électriques du système.
	- Des attaches textiles et une pochette amovible pour maintenir et protéger l’électronique.


Les choix de matériaux visent à préserver une apparence légère et fluide, tout en laissant la lumière traverser le tissu.


## 6. Développement du prototype


Le projet sera développé progressivement afin de valider l’interaction avant de finaliser la confection du vêtement.

**Étape 1:** Expérimentation électronique

- Tester le Circuit Playground Express, comprendre les données de l’accéléromètre et réaliser de premières animations lumineuses.
  
**Étape 2:** Programmation de l’interaction

- Connecter les DEL au Circuit Playground Express

- Créer et tester plusieurs comportements lumineux en fonction des mouvements détectés.

**Étape 3:** Intégration 

- Fixer les lumières et les composants électroniques au vêtement en privilégiant un montage amovible.

**Étape 5:** Tests et ajustements

- Faire essayer la jupe à la danseuse, observer les réactions lumineuses, vérifier le confort et corriger les problèmes techniques.

## 7. Questions et défis à explorer

Plusieurs aspects restent à expérimenter au cours du prototypage :

- Comment distinguer les mouvements lents des mouvements rapides à partir des données de l’accéléromètre ?

- Comment programmer des animations qui paraissent fluides et naturelles ?

- Comment répartir les lumières pour qu’elles soient visibles à travers le tissu ?

- Comment alimenter les DEL sans alourdir le vêtement ?

- Comment fixer les composants de manière sécuritaire tout en permettant leur retrait sans endommager le matériel ?

Ces questions guideront les expérimentations et les décisions de conception.

## 8. Format de présentation

Pour la présentation finale du projet, nous souhaitons mettre en scène une courte chorégraphie interprétée par une danseuse, idéalement une ballerine. Ce choix permettrait de mettre en valeur la fluidité, la légèreté et l’élégance des mouvements, tout en faisant ressortir l’inspiration du projet : la méduse et ses déplacements dans l’eau.
L’objectif de cette présentation est de démontrer concrètement l’interaction entre les mouvements du corps et les animations lumineuses du Jellyfish. Grâce à son accéléromètre, le Circuit Playground Express détectera les variations de mouvement de la danseuse et déclenchera différentes réactions lumineuses. Ainsi, la lumière deviendra une extension du mouvement plutôt qu’un simple élément décoratif du costume.

## Conclusion

« Jellyfish » propose une exploration du vêtement en tant qu’interface interactive. En combinant le textile, la programmation et la lumière, le projet vise à créer une expérience où le corps influence directement l’apparence du vêtement.

Le prototype permettra d’explorer comment une interaction simple peut donner vie à un objet porté et transformer un mouvement quotidien en une expression lumineuse inspirée du monde aquatique.

----

Les modules 2 et 3 sont dans le **JOURNAL DE BORD** de la branche main

---

*Nous avons utilisé l'intelligence artificielle pour nous aider avec le code et le montage du circuit*

---

**Nous avons apporté des modifications dans notre code puisqu'au moment de la présentation finale, nous avons rencontré des problèmes avec des délais entre les animations et les modes des animations. Nous avons tout arrangé et nous avons aussi inversé les modes statique et lent pour de la cohérence**
