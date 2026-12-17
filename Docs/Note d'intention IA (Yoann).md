### Note d'intention : mon utilisation de l'IA (Yoann Joseph)
## Claude
J'utilise Claude avec deux modes : un mode canard, et un mode avec indices ou solution achetés.

Avant tout prompt, je dois remplir un fichier Journal.md qui me sert à poser mon problème : ce que j'ai essayé, mes hypothèses, et si ça vaut vraiment le coup de demander à Claude.

Ensuite, Claude passe automatiquement en mode canard et démarre un chrono. Il reformule ce que je lui ai dit et me pose des questions non orientées. Bien souvent, il me demande de poser le problème avec un exemple.

Si, au bout d'un certain temps (20 min de décembre à février, 40 min de mars à avril, 60 min de mai à juin), je suis toujours bloqué, je peux acheter des indices ou une solution (1 pt l'indice, 3 pts la solution, jamais de code), à condition d'avoir assez de points.

Pour gagner des points, je dois résoudre un problème et pouvoir réexpliquer ma solution à Claude. Ça rapporte 3 points, moins 1 par indice acheté, dans la limite d'un plafond. Si je trouve avant la fin du temps minimum, ça rapporte 0. C'est moi qui tiens le compte de mes points, pas Claude, et par souci de transparence je reste honnête dessus.

Le but de ce cadre est de ne plus avoir besoin de l'IA d'ici juin 2027. Sur ce projet, je n'ai acheté ni indice ni solution à Claude. Je lui ai aussi posé des questions de cours (constructeurs de copie et de déplacement, arena, hachage de Zobrist), et j'ai partagé quelques extraits de code et une slide du cours. Il m'a aussi aidé à rédiger cette note.

- Exemple avec Claude : std::find sur mes nodes (11/12)

Prompt représentatif : « mon std::find ne fonctionne pas avec CurrentNode », avec mon journal rempli : message d'erreur, hypothèse, ce que j'avais essayé (une surcharge d'operator==) et 51 min de recherche seul.
Ce que Claude a répondu (résumé) : pas de solution ni de code. Il a reformulé mon problème, puis m'a demandé d'expliquer ma ligne return this == other; mot par mot et de dire ce que « le même objet » voulait dire pour moi.
Ce qui était juste / faux / incomplet : ses questions m'ont fait voir que je comparais un pointeur avec un Node, alors que je voulais savoir si les deux étaient au même endroit en mémoire. Mon hypothèse de départ (std::find ne renvoie pas de bool) n'était pas la bonne. Vers la fin, ses questions devenaient un peu orientées. Il n'a pas voulu répondre à ma question sur Node& et les pointeurs, parce qu'elle touchait à mon problème.
Ce que j'en ai fait et comment j'ai vérifié : J'ai corrigé mon operator== moi-même : au lieu de passer par le pointeur this, je compare l'id que je stocke dans chaque node. Ça me permet de différencier les nodes même s'ils se ressemblent, sans devoir comparer leurs adresses mémoire. J'ai vérifié en recompilant : l'erreur sur std::find avait disparu.

## Aperçu IA de Google

Je l'ai utilisé pour des outils (std::views, std::distance, std::advance), avec des exemples génériques que j'ai adaptés et testés moi-même.

Je l'ai aussi utilisé pour des questions liées directement à mon MCTS. Il m'a surtout donné des explications et m'a dit quoi faire, donc il m'a soufflé des réponses que je n'avais pas encore trouvées. Je l'ai désactivé depuis.

- Exemple 1, le stockage des nodes. Prompt : « Donc pas de pattern composite sur l'arbre mais ça risque pas de faire exploser le cache si j'ai un conteneur de 60k Node ? » Il m'a conseillé un seul tableau contigu, des index à la place des pointeurs et des enfants rangés côte à côte, plus deux façons de réutiliser l'arbre d'un tour à l'autre. Au départ, je retrouvais l'id de mes nodes avec des itérateurs. J'ai ensuite repris son idée de stockage contigu avec des index dans ma version du MCTS. La version rendue utilise finalement celle de Tom, mon coéquipier, et pas la mienne. Je n'ai pas mesuré le gain de performance de mon stockage.

- Exemple 2, la racine carrée de l'UCT. Prompt : « enlever la racine carré dans le UCT du MCTS vaut le coup ? » Il m'a répondu que non en général, car le gain de temps est minime, et m'a proposé des alternatives. J'étais plutôt d'accord : pour moi, c'est une optimisation de bout de chandelle. J'ai donc gardé la racine carrée, sans mesurer le gain moi-même. En cherchant comment approximer une racine, j'ai aussi vu du code Python générique, que je n'ai pas utilisé.
