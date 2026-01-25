// Remova o require se estiver usando apenas no navegador, ou mantenha se for um bundler
// const { default: firebase } = require("firebase/compat/app");

let btn_login = document.getElementById("btn_login");
let btn_register = document.getElementById("btn_register");
let nameUserDiv = document.getElementById("nameUserdiv"); // Garanta que o ID no HTML seja esse
let title = document.getElementById("title"); 
let btnconfirmar = document.getElementById('btn_acesso'); // Corrigido de DocumentSnapshot para document

let inputName = document.getElementById("nameUser");
let inputEmail = document.getElementById("email"); 
let inputPassword = document.getElementById("password");

function limparCampos() {
    if(inputName) inputName.value = "";
    if(inputEmail) inputEmail.value = "";
    if(inputPassword) inputPassword.value = "";
}

function hiddenname() {
    // Usando a variável correta: nameUserDiv
    nameUserDiv.style.maxHeight = "0";
    nameUserDiv.style.padding = "0"; // Adicionado para garantir que o espaço suma
    nameUserDiv.style.margin = "0";
    nameUserDiv.style.overflow = "hidden";

    title.innerHTML = "Login";
    btn_login.classList.add("disable");
    btn_register.classList.remove("disable");
}

function showname() {
    nameUserDiv.style.maxHeight = "100px"; // Aumentado para garantir visibilidade
    nameUserDiv.style.margin = "20px 0";
    nameUserDiv.style.padding = "10px 0"; 
    
    title.innerHTML = "Register";
    btn_register.classList.add("disable");
    btn_login.classList.remove("disable");
}

btn_login.onclick = function (e) {
    e.preventDefault(); // Evita que a página recarregue se for um botão de form
    hiddenname();
    limparCampos();
};

btn_register.onclick = function (e) {
    e.preventDefault();
    showname();
    limparCampos();
};
var luigisDebt = 140;
luigisDebt = luigisDebt - 35;
console.log(luigisDebt);
