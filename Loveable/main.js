const waiting = [];
const treated = [];
const history = [];

const waitingContainer = document.getElementById("waitingPatients");
const treatedContainer = document.getElementById("treatedPatients");

function render() {
  waitingContainer.innerHTML = "";
  treatedContainer.innerHTML = "";

  waiting.forEach(p => {
    const card = document.createElement("div");
    card.className = "patient-card";
    card.innerHTML = `
      <strong>${p.name} (ID: ${p.id})</strong>
      <p>Age: ${p.age}, Gender: ${p.gender}</p>
      <p>Disease: ${p.disease}</p>
      <p>Complaint: ${p.complaint}</p>
    `;
    waitingContainer.appendChild(card);
  });

  treated.forEach(p => {
    const card = document.createElement("div");
    card.className = "patient-card treated";
    card.innerHTML = `
      <strong>${p.name} (ID: ${p.id})</strong>
      <p>Age: ${p.age}, Gender: ${p.gender}</p>
      <p>Disease: ${p.disease}</p>
      <p>Complaint: ${p.complaint}</p>
    `;
    treatedContainer.appendChild(card);
  });
}

// Add Patient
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
  waiting.push(patient);
  history.push({ action: "ADD", patient });
  render();
  e.target.reset();
});

// Treat Next
document.getElementById("treatBtn").addEventListener("click", () => {
  if (waiting.length === 0) return alert("No patients to treat");
  const p = waiting.shift();
  treated.push(p);
  history.push({ action: "TREAT", patient: p });
  render();
});

// Undo
document.getElementById("undoBtn").addEventListener("click", () => {
  if (history.length === 0) return alert("Nothing to undo");
  const last = history.pop();
  if (last.action === "ADD") waiting.pop();
  if (last.action === "TREAT") {
    treated.pop();
    waiting.unshift(last.patient);
  }
  render();
});

render();