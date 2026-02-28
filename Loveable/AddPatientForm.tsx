import { useState } from "react";
import { Button } from "@/components/ui/button";
import { Input } from "@/components/ui/input";
import { Label } from "@/components/ui/label";
import { Textarea } from "@/components/ui/textarea";
import {
  Select,
  SelectContent,
  SelectItem,
  SelectTrigger,
  SelectValue,
} from "@/components/ui/select";
import { UserPlus } from "lucide-react";
import type { Patient } from "@/hooks/usePatientManager";
import { toast } from "sonner";

interface AddPatientFormProps {
  onAdd: (patient: Patient) => string | null;
}

const AddPatientForm = ({ onAdd }: AddPatientFormProps) => {
  const [form, setForm] = useState({
    id: "",
    name: "",
    age: "",
    gender: "",
    disease: "",
    complaint: "",
  });

  const handleSubmit = (e: React.FormEvent) => {
    e.preventDefault();
    if (!form.name || !form.id || !form.age || !form.gender || !form.disease) {
      toast.error("Please fill in all required fields.");
      return;
    }
    const patient: Patient = {
      id: parseInt(form.id),
      name: form.name,
      age: parseInt(form.age),
      gender: form.gender,
      disease: form.disease,
      complaint: form.complaint,
    };
    const err = onAdd(patient);
    if (err) {
      toast.error(err);
    } else {
      toast.success(`Patient "${form.name}" added to queue.`);
      setForm({ id: "", name: "", age: "", gender: "", disease: "", complaint: "" });
    }
  };

  return (
    <form
      onSubmit={handleSubmit}
      className="bg-card rounded-xl p-6 shadow-card border border-border/50 space-y-4"
    >
      <h2 className="font-heading font-bold text-lg text-card-foreground flex items-center gap-2">
        <UserPlus className="w-5 h-5 text-primary" />
        Add New Patient
      </h2>

      <div className="grid grid-cols-1 sm:grid-cols-2 gap-4">
        <div className="space-y-1.5">
          <Label htmlFor="name">Full Name *</Label>
          <Input
            id="name"
            placeholder="John Doe"
            value={form.name}
            onChange={(e) => setForm({ ...form, name: e.target.value })}
          />
        </div>
        <div className="space-y-1.5">
          <Label htmlFor="id">Patient ID *</Label>
          <Input
            id="id"
            type="number"
            placeholder="1001"
            value={form.id}
            onChange={(e) => setForm({ ...form, id: e.target.value })}
          />
        </div>
        <div className="space-y-1.5">
          <Label htmlFor="age">Age *</Label>
          <Input
            id="age"
            type="number"
            placeholder="30"
            value={form.age}
            onChange={(e) => setForm({ ...form, age: e.target.value })}
          />
        </div>
        <div className="space-y-1.5">
          <Label htmlFor="gender">Gender *</Label>
          <Select
            value={form.gender}
            onValueChange={(val) => setForm({ ...form, gender: val })}
          >
            <SelectTrigger id="gender">
              <SelectValue placeholder="Select gender" />
            </SelectTrigger>
            <SelectContent>
              <SelectItem value="Male">Male</SelectItem>
              <SelectItem value="Female">Female</SelectItem>
              <SelectItem value="Other">Other</SelectItem>
            </SelectContent>
          </Select>
        </div>
        <div className="space-y-1.5 sm:col-span-2">
          <Label htmlFor="disease">Disease / Condition *</Label>
          <Input
            id="disease"
            placeholder="e.g. Fracture, Flu, Chest Pain"
            value={form.disease}
            onChange={(e) => setForm({ ...form, disease: e.target.value })}
          />
        </div>
        <div className="space-y-1.5 sm:col-span-2">
          <Label htmlFor="complaint">Complaint (optional)</Label>
          <Textarea
            id="complaint"
            placeholder="Any additional notes..."
            value={form.complaint}
            onChange={(e) => setForm({ ...form, complaint: e.target.value })}
            rows={2}
          />
        </div>
      </div>

      <Button type="submit" className="w-full">
        <UserPlus className="w-4 h-4 mr-2" />
        Add to Queue
      </Button>
    </form>
  );
};

export default AddPatientForm;
