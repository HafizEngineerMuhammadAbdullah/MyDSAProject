import { useState, useCallback } from "react";

export interface Patient {
  id: number;
  name: string;
  age: number;
  gender: string;
  disease: string;
  complaint: string;
}

type HistoryEntry = { action: "ADD" | "TREAT"; patient: Patient };

export function usePatientManager() {
  const [waitingQueue, setWaitingQueue] = useState<Patient[]>([]);
  const [treatedList, setTreatedList] = useState<Patient[]>([]);
  const [history, setHistory] = useState<HistoryEntry[]>([]);

  const isDuplicateID = useCallback(
    (id: number) =>
      waitingQueue.some((p) => p.id === id) ||
      treatedList.some((p) => p.id === id),
    [waitingQueue, treatedList]
  );

  const addPatient = useCallback(
    (patient: Patient): string | null => {
      if (isDuplicateID(patient.id)) {
        return `Patient with ID ${patient.id} already exists!`;
      }
      setWaitingQueue((prev) => [...prev, patient]);
      setHistory((prev) => [...prev, { action: "ADD", patient }]);
      return null;
    },
    [isDuplicateID]
  );

  const treatPatient = useCallback((): string | null => {
    if (waitingQueue.length === 0) return "No patients to treat.";
    const patient = waitingQueue[0];
    setWaitingQueue((prev) => prev.slice(1));
    setTreatedList((prev) => [...prev, patient]);
    setHistory((prev) => [...prev, { action: "TREAT", patient }]);
    return null;
  }, [waitingQueue]);

  const undoLastAction = useCallback((): string | null => {
    if (history.length === 0) return "Nothing to undo.";
    const last = history[history.length - 1];

    if (last.action === "ADD") {
      setWaitingQueue((prev) => prev.slice(0, -1));
    } else if (last.action === "TREAT") {
      setTreatedList((prev) => prev.slice(0, -1));
      setWaitingQueue((prev) => [last.patient, ...prev]);
    }

    setHistory((prev) => prev.slice(0, -1));
    return null;
  }, [history]);

  return {
    waitingQueue,
    treatedList,
    history,
    addPatient,
    treatPatient,
    undoLastAction,
    isDuplicateID,
  };
}
