## Guide d'installation

Ce tutoriel nécessite une machine virtuelle ou un ordinateur Linux, fonctionnant avec Ubuntu 24.04.

# 1) Installation de tous les fichiers nécessaires à la simulation (ROS2 + extensions)

### 1.1) Installation de git
Pour installer git : 
* Ouvrir un terminal à la racine de votre PC
* Faire :
```bash
sudo apt install git
sudo apt update
```

### 1.2) Installation de ROS2 Jazzy
Pour cela, suivre le tuto suivant : https://docs.ros.org/en/jazzy/Installation/Ubuntu-Install-Debs.html

Les lignes à executer sont les suivantes (le passage de la configuration locale en anglais est obligatoire) :
```bash
locale  # check for UTF-8
sudo apt update && sudo apt install locales
sudo locale-gen en_US en_US.UTF-8
sudo update-locale LC_ALL=en_US.UTF-8 LANG=en_US.UTF-8
export LANG=en_US.UTF-8
locale  # verify settings
```
Ensuite faire

```bash
sudo apt install software-properties-common
sudo add-apt-repository universe
```
```bash
sudo apt update && sudo apt install curl -y
export ROS_APT_SOURCE_VERSION=$(curl -s https://api.github.com/repos/ros-infrastructure/ros-apt-source/releases/latest | grep -F "tag_name" | awk -F\" '{print $4}')
curl -L -o /tmp/ros2-apt-source.deb "https://github.com/ros-infrastructure/ros-apt-source/releases/download/${ROS_APT_SOURCE_VERSION}/ros2-apt-source_${ROS_APT_SOURCE_VERSION}.$(. /etc/os-release && echo ${UBUNTU_CODENAME:-${VERSION_CODENAME}})_all.deb"
sudo dpkg -i /tmp/ros2-apt-source.deb
```
Ces lignes servent à installer les dépôts de ROS2.

Pour permettre le colcon build, on installe les outils de développement, puis on source obligatoirement l'environnement ROS 2 de base :
```bash
sudo apt update && sudo apt install ros-dev-tools
source /opt/ros/jazzy/setup.bash
```

Et enfin :
```bash
sudo apt update
sudo apt upgrade
sudo apt install ros-jazzy-desktop
```
ROS2 est maintenant installé.

### 1.3) Installation d'extensions indispensables à la simulation
Exécuter les lignes suivantes :
```bash
sudo apt update 
sudo apt install python3-xmlschema xsltproc xterm doxygen -y
```
Ces lignes servent à installer des extensions de python3, le logiciel permettant d'ouvrir les noeuds dans des fenêtres xterm séparées, ainsi que doxygen permettant de créer la documentation du projet.

### 1.4) Installation annexes
Il peut être bon d'installer en plus sur les PC Vs Code, pour visualiser proprement le code en C++. Cette application est téléchargeable sur le lien suivant : https://code.visualstudio.com/download

# 2) Récupération et compilation de l'espace de travail (Workspace) et de CoppeliaSim :

### 2.1) Récupération du dossier GitHub sur votre espace de travail :
Pour cela, exécutez dans votre espace de travail :
```bash
git clone https://github.com/ngueveu/shuttles-and-robots-challenge-for-students.git
```

### 2.2) Compilation globale de ros_ws
Avant de compiler l'interface du simulateur, il est nécessaire de compiler l'intégralité des packages ROS 2 de notre projet. Ouvrez un nouveau terminal puis déplacez vous ici : `shuttles-and-robots-challenge-for-students/celluleflexible/ros_ws`, exécutez alors:
```bash
cd shuttles-and-robots-challenge-for-students/celluleflexible/ros_ws
```
```bash
source /opt/ros/jazzy/setup.bash
```
```bash
colcon build --symlink-install
```
```bash
source install/setup.bash
```
La dernière ligne permet de charger (sourcer) votre espace de travail local afin que ROS 2 reconnaisse vos packages personnalisés.

### 2.3) Compilation du dossier simROS2interface de CoppeliaSim
Dans le même terminal (pour conserver l'environnement ROS 2 et le workspace sourcés), déplacez-vous dans le dossier de CoppeliaSim :
```bash
cd ../CoppeliaSim
```
Définissez le chemin absolu vers le dossier CoppeliaSim pour l'outil de build :
```bash
export COPPELIASIM_ROOT_DIR=$PWD
```

Enfin, exécutez et attendez la fin de la compilation de l'interface :
```bash
colcon build --packages-select sim_ros2_interface --symlink-install
```
```bash
cd ../../..
```
Vous pouvez alors fermer ce terminal.

# 3) Lancement de la simulation :
Le dossier est maintenant prêt pour lancer la simulation. On ouvre un nouveau terminal et on se positionne dans le dossier principal (contenant `etu` et `celluleflexible`).
```bash
cd shuttles-and-robots-challenge-for-students
```

Configurer le terminal et (re-)initialiser l'environnement de travail (à refaire si vous fermez le terminal, ou arrêtez la simulation de manière incorrecte) : avant d'exécuter les scripts fournis, il faut impérativement sourcer ROS 2 ainsi que notre workspace local. Pour ce faire, exécuter les lignes suivantes :
```bash
source /opt/ros/jazzy/setup.bash
```
```bash
cd celluleflexible/ros_ws
source install/setup.bash
```
```bash
cd ../..
```
Simulations : A présent nous pouvons lancer différentes simulations. Toutes ces manipulations se font à partir du dossier `etu`. Prenons l'exemple du cas illustratif Tuto_Basique initialement fourni.
* Pour se positionner dans le dossier `etu`:
  ```bash
     cd etu
   ```
* Pour récupérer l'exemple Tuto_Basique et le ramener à la racine du dossier etu:
  ```bash
     cp exemple/Tuto_Basique.main_commande.cpp .
   ```
* Pour compiler les modifications :
  ```bash
     source script0_Compile.sh Tuto_Basique data_P2_E34_1_1_r0
   ```
* Pour lancer l'exécution de la simulation :
  ```bash
     ./script1_Run.sh
   ```
* Pour récupérer les logs après la fin de la simulation et valider son bon déroulement
  ```bash
     ./script2_GetSimuOutput.sh Tuto_Basique data_P2_E34_1_1_r0
     ./script3_Validation.sh Tuto_Basique data_P2_E34_1_1_r0
   ```
* Pour générer la documentation associée au fichier de commande (doc qui sera générée dans le dossier etu/docfromcpp)
  ```bash
     ./script4_Documentation.sh Tuto_Basique
   ```

