const waiting = [];
const treated = [];
const history = [];

const waitingTable = document.querySelector("#waitingTable tbody");
const treatedTable = document.querySelector("#treatedTable tbody");

function renderTables() {
  // Render waiting patients
  waitingTable.innerHTML = "";
  waiting.forEach((p, index) => {
    const row = `<tr>
      <td>${p.id}</td>
      <td>${p.name}</td>
      <td>${p.age}</td>
      <td>${p.gender}</td>
      <td>${p.disease}</td>
      <td>${p.complaint}</td>
    </tr>`;
    waitingTable.innerHTML += row;
  });

  // Render treated patients
  treatedTable.innerHTML = "";
  treated.forEach((p, index) => {
    const row = `<tr>
      <td>${p.id}</td>
      <td>${p.name}</td>
      <td>${p.age}</td>
      <td>${p.gender}</td>
      <td>${p.disease}</td>
      <td>${p.complaint}</td>
    </tr>`;
    treatedTable.innerHTML += row;
  });
}

document.getElementById("patientForm").addEventListener("submit", (e) => {
  e.preventDefault();
  const patient = {
    id: document.getElementById("id").value,
    name: document.getElementById("name").value,
    age: document.getElementById("age").value,
    gender: document.getElementById("gender").value,
    disease: document.getElementById("disease").value,
    complaint: document.getElementById("complaint").value
  };

  // Add to waiting and history
  waiting.push(patient);
  history.push({ action: "ADD", patient });
  renderTables();

  e.target.reset();
});

document.getElementById("treatBtn").addEventListener("click", () => {
  if (waiting.length === 0) return alert("No patients to treat");
  const p = waiting.shift();
  treated.push(p);
  history.push({ action: "TREAT", patient: p });
  renderTables();
});

document.getElementById("undoBtn").addEventListener("click", () => {
  if (history.length === 0) return alert("Nothing to undo");
  const last = history.pop();
  if (last.action === "ADD") {
    waiting.pop();
  } else if (last.action === "TREAT") {
    treated.pop();
    waiting.unshift(last.patient);
  }
  renderTables();
});

renderTables();