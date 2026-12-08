/* blocnotes1.js */
function init() {
    console.log("lancement");
    chargementListenotes();
}
function gestionClicBouton() {
    let textInput = document.getElementById("entreenote");
    let note = textInput.value; 
    if (note == "") {
        alert("Veuillez entrer une note");
    } 
	//Partie 5
	
    else{

		//Partie 5
        let listenotesTableau = recupSauvegardeTableau("listenotes");
        //Verification de présence
        if (listenotesTableau.indexOf(note) !== -1) {
            alert("Cette note existe déjà !");
            return;
        }
		//fin partie 5

		//Partie 1 :
        console.log("Ajout de " + note);
        let li = document.createElement("li");
        li.innerHTML = note;

	        //partie 2
    	    //Ajout d’un gestionnaire d’événement au clic
        li.addEventListener("click", gestionClicNote);
        	//fin Partie 2
		
        let ul = document.getElementById("listenotes");
        ul.appendChild(li);
		//fin partie 1

        //parite 3
        //Sauvegarde dans le localStorage
        sauve(note);
    }
	
}
//partie 2
function gestionClicNote(evenement) {
    let note = evenement.target;
    let ul = document.getElementById("listenotes");
    
	//Partie 4
	//confirmation de suppression
	if(confirm("Are you sur ?") == true){
		ul.removeChild(note);
		//partie 3 
		//Supprime aussi de la sauvegarde
		efface(note);
	}
} 
//fin partie 2

//partie 3
function sauve(item) {
	let listenotesTableau = recupSauvegardeTableau("listenotes");
	listenotesTableau.push(item);
	localStorage.setItem("listenotes", JSON.stringify(listenotesTableau));
	console.log(localStorage.getItem("listenotes"));
}

function efface(item) {
	let listenotesTableau = recupSauvegardeTableau("listenotes");
	let position=listenotesTableau.indexOf(item);
	console.log(position);
	listenotesTableau.splice(position,1);
	localStorage.setItem("listenotes", JSON.stringify(listenotesTableau));
	console.log(localStorage.getItem("listenotes"));
}

function chargementListenotes() {
	let listenotesTableau = recupSauvegardeTableau("listenotes");
	let ul = document.getElementById("listenotes");
	if (listenotesTableau != null) {
		for (let i = 0; i < listenotesTableau.length; i++) {
			let li = document.createElement("li");
			li.innerHTML = listenotesTableau[i];
			li.onclick= gestionClicNote;
			ul.appendChild(li);
		}
	}
}

function recupSauvegardeTableau(nomTableau) {
	let listenotesTableau = localStorage.getItem(nomTableau);
	console.log(localStorage.getItem(nomTableau));
	if (listenotesTableau == null || listenotesTableau == "") {
		listenotesTableau = new Array();
	}
	else {
		listenotesTableau = JSON.parse(listenotesTableau);
		console.log(localStorage.getItem(nomTableau));
	}
	return listenotesTableau;
}
//fin partie 3
