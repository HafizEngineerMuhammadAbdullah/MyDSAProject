import type { Patient } from "@/hooks/usePatientManager";
import {
  Table,
  TableBody,
  TableCell,
  TableHead,
  TableHeader,
  TableRow,
} from "@/components/ui/table";
import { Badge } from "@/components/ui/badge";
import { Clock, CheckCircle } from "lucide-react";

interface PatientTableProps {
  patients: Patient[];
  type: "waiting" | "treated";
}

const PatientTable = ({ patients, type }: PatientTableProps) => {
  const isWaiting = type === "waiting";

  if (patients.length === 0) {
    return (
      <div className="bg-card rounded-xl p-8 shadow-card border border-border/50 text-center">
        <p className="text-muted-foreground">
          {isWaiting ? "No patients waiting." : "No treated patients yet."}
        </p>
      </div>
    );
  }

  return (
    <div className="bg-card rounded-xl shadow-card border border-border/50 overflow-hidden">
      <div className="px-5 py-4 border-b border-border/50 flex items-center gap-2">
        {isWaiting ? (
          <Clock className="w-4 h-4 text-warning" />
        ) : (
          <CheckCircle className="w-4 h-4 text-success" />
        )}
        <h3 className="font-heading font-semibold text-card-foreground">
          {isWaiting ? "Waiting Queue" : "Treated Patients"}
        </h3>
        <Badge
          variant="secondary"
          className="ml-auto"
        >
          {patients.length}
        </Badge>
      </div>
      <Table>
        <TableHeader>
          <TableRow>
            <TableHead className="w-16">#</TableHead>
            <TableHead>ID</TableHead>
            <TableHead>Name</TableHead>
            <TableHead>Age</TableHead>
            <TableHead>Gender</TableHead>
            <TableHead>Disease</TableHead>
            <TableHead>Complaint</TableHead>
          </TableRow>
        </TableHeader>
        <TableBody>
          {patients.map((p, i) => (
            <TableRow key={`${p.id}-${i}`}>
              <TableCell className="text-muted-foreground font-medium">
                {i + 1}
              </TableCell>
              <TableCell className="font-mono font-medium">{p.id}</TableCell>
              <TableCell className="font-medium">{p.name}</TableCell>
              <TableCell>{p.age}</TableCell>
              <TableCell>{p.gender}</TableCell>
              <TableCell>
                <Badge variant="outline">{p.disease}</Badge>
              </TableCell>
              <TableCell className="text-muted-foreground max-w-[200px] truncate">
                {p.complaint || "—"}
              </TableCell>
            </TableRow>
          ))}
        </TableBody>
      </Table>
    </div>
  );
};

export default PatientTable;
