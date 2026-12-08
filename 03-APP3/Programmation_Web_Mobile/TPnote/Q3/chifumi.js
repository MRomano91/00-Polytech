let compte_tour ;
let s_ordi ;
let s_player ;
init();
function init(){
    console.log("Start");
    compte_tour = 0;
    s_player = 0 ;
    s_ordi = 0 ;
    document.getElementById('Explique').style.display = "none" ;
    document.getElementById('regles').style.display = "none" ;
}

function getRandomInt(max) {
  return Math.floor(Math.random() * max);
}

function gagnant(j1 , j2){
    if (j1 == j2 ){return 'egal';}

}
function aide (){
    document.getElementById('regles').style.display = "inline-block" ;
}
function playRound(choixUtilisateur){
    compte_tour = compte_tour+1;

    console.log("Choix de " + choixUtilisateur);
    console.log("Tour de " + compte_tour);

    let choix = getRandomInt(5) ;
    if (choix == 0){ordi = 'rock';}
    else if (choix == 1){ordi = 'paper';}
    else if (choix == 2){ordi = 'scissors';}
    else if (choix == 3){ordi = 'lizard';}
    else if (choix == 4){ordi = 'spock';}
    else {ordi = 'abandon';}

    let gagnant = gagnant(ordi,choixUtilisateur)
    if(gagnant == 'egal'){
        document.getElementById('Explique').style.display = "inline-block";
    }
    else if(gagnant == 'ordi'){
        s_ordi = s_ordi + 1 ;
    }
    
    else if(gagnant == 'player'){
        s_ordi = s_player + 1 ;
    }
    else{console.log('Error : Pas de gagant');}
}

