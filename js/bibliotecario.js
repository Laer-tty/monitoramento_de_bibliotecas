const LIMITE_RUIDO = 60;
const STORAGE_KEY = "logs_biblioteca";

let estadoAnterior = {
  climaIdeal: null,
  ruidoIdeal: null,
  cabine1: null,
  cabine2: null,
};

function atualizarTela(data) {
  if (data.temperatura !== undefined) {
    document.getElementById("temp").textContent =
      data.temperatura.toFixed(1) + " °C";
  }

  if (data.umidade !== undefined) {
    document.getElementById("hum").textContent =
      data.umidade.toFixed(1) + " %";
  }

  atualizarCabines(data);
  verificarAlertas(data);
  registrarMudancas(data);
}

function atualizarCabines(data) {
  const cab1 = document.getElementById("movimento1");
  cab1.textContent = data.movimento1 == 1 ? "Ocupada" : "Livre";
  cab1.className = data.movimento1 == 1 ? "sensor-value alerta" : "sensor-value ok";

  const cab2 = document.getElementById("movimento2");
  cab2.textContent = data.movimento2 == 1 ? "Ocupada" : "Livre";
  cab2.className = data.movimento2 == 1 ? "sensor-value alerta" : "sensor-value ok";
}

function verificarAlertas(data) {
  const boxClima = document.getElementById("box-clima");
  const iconeClima = document.getElementById("icone-clima");
  const textoClima = document.getElementById("texto-clima");

  const tempAlta = data.temperatura !== undefined && data.temperatura > 24;
  const humAlta = data.umidade !== undefined && data.umidade > 65;

  if (tempAlta && humAlta) {
    boxClima.className = "notification is-danger";
    iconeClima.className = "fa-solid fa-triangle-exclamation";
    textoClima.textContent = "Temperatura e umidade acima do recomendado.";
  } else if (tempAlta) {
    boxClima.className = "notification is-warning";
    iconeClima.className = "fa-solid fa-temperature-high";
    textoClima.textContent = "Temperatura acima do recomendado.";
  } else if (humAlta) {
    boxClima.className = "notification is-danger";
    iconeClima.className = "fa-solid fa-droplet";
    textoClima.textContent = "Umidade acima do recomendado.";
  } else {
    boxClima.className = "notification is-success";
    iconeClima.className = "fa-solid fa-circle-check";
    textoClima.textContent = "Temperatura e umidade dentro das condições ideais.";
  }

  const boxRuido = document.getElementById("box-ruido");
  const iconeRuido = document.getElementById("icone-ruido");
  const textoRuido = document.getElementById("texto-ruido");

  const excessoRuido =
    data.alerta_ruido == 1 ||
    (data.ruido !== undefined && data.ruido > LIMITE_RUIDO);

  if (excessoRuido) {
    boxRuido.className = "notification is-danger";
    iconeRuido.className = "fa-solid fa-volume-high";
    textoRuido.textContent = "Excesso de ruído detectado! Solicite silêncio no ambiente.";
  } else {
    boxRuido.className = "notification is-success";
    iconeRuido.className = "fa-solid fa-volume-off";
    textoRuido.textContent = "Nível de ruído adequado para estudo.";
  }
}

function registrarMudancas(data) {
  const tempAlta = data.temperatura !== undefined ? data.temperatura > 24 : false;
  const humAlta = data.umidade !== undefined ? data.umidade > 65 : false;
  const excessoRuido =
    data.alerta_ruido == 1 ||
    (data.ruido !== undefined && data.ruido > LIMITE_RUIDO);

  const climaIdeal = !tempAlta && !humAlta;
  const ruidoIdeal = !excessoRuido;
  const cab1Ocupada = data.movimento1 == 1;
  const cab2Ocupada = data.movimento2 == 1;

  // Só registra se houver mudança em algum dos estados
  const houveMudanca =
    estadoAnterior.climaIdeal !== climaIdeal ||
    estadoAnterior.ruidoIdeal !== ruidoIdeal ||
    estadoAnterior.cabine1 !== cab1Ocupada ||
    estadoAnterior.cabine2 !== cab2Ocupada;

  if (!houveMudanca) return;

  estadoAnterior = {
    climaIdeal,
    ruidoIdeal,
    cabine1: cab1Ocupada,
    cabine2: cab2Ocupada,
  };

  // Define o texto exato combinando sempre Clima e Ruído
  let ocorrenciaTexto = "";
  if (climaIdeal && ruidoIdeal) {
    ocorrenciaTexto = "Clima e ruído ideal";
  } else if (climaIdeal && !ruidoIdeal) {
    ocorrenciaTexto = "Clima ideal e excesso de ruído";
  } else if (!climaIdeal && ruidoIdeal) {
    ocorrenciaTexto = "Clima não ideal e ruído ideal";
  } else {
    ocorrenciaTexto = "Clima não ideal e excesso de ruído";
  }

  const logs = JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]");

  logs.unshift({
    dataHora: new Date().toLocaleString("pt-BR"),
    cabine1: cab1Ocupada ? "Ocupada" : "Livre",
    cabine2: cab2Ocupada ? "Ocupada" : "Livre",
    tudoIdeal: climaIdeal && ruidoIdeal,
    ocorrencia: ocorrenciaTexto,
  });

  if (logs.length > 100) logs.pop();
  localStorage.setItem(STORAGE_KEY, JSON.stringify(logs));
}

conectarMQTT(atualizarTela, function (conectado) {
  const status = document.getElementById("status");
  status.textContent = conectado ? "Conectado" : "Reconectando...";
  status.className = conectado
    ? "has-text-centered status-ok"
    : "has-text-centered status-erro";
});
