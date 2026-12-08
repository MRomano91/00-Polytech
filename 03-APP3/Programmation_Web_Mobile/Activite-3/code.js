

/*Questios 1 à 4 :
function print (s) {
    alert("Nous interrompons cette page Web pour une petite annonce... \n" + s);
} 
function facto(n){
    res = 1;
    for(let i=1; i<n; i++){
        res = res * i;
    }
    return res ;
}
function tests_val_exp (max){
    let e = 0;
    for(let i=1; i<max; i++){
        e = e + (1/facto(i));
    }
    return e ;
}

console.log(tests_val_exp(10)) ;
console.log("Hello world") ;

//print("Hello");
*/

function gestionclic(){
    document.getElementById('test').style.color='red';
}

function change_police(){
    let elem = document.getElementById("title");
    elem.style.backgroundColor="red";
    elem.style.textAlign="center";
    elem.style.fontSize="60px"; 
    elem.style.fontStyle = "italic";
}

function make_it(s){
    if (s=='red'){
        document.getElementById('red').style.fontWeight = "Bold";
        document.getElementById('blue').style.fontWeight = "normal" ;
        document.getElementById('img').src='logo_rouge.png';
    }
    else if (s=='blue'){
        document.getElementById('blue').style.fontWeight = "Bold";
        document.getElementById('red').style.fontWeight = "normal" ;
        document.getElementById('img').src='logo_pops.png';
    }
    else{
        console.log("Problème image")
    }
}

function change_img (s){
    if (s=='rouge'){
        document.getElementById('img').src='logo_rouge.png';
    }
    else if (s=='bleu'){
        document.getElementById('img').src='logo_pops.png';
    }
    else{
        console.log("Problème image")
    }
}

