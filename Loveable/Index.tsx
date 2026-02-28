import { usePatientManager } from "@/hooks/usePatientManager";
import StatsCards from "@/components/StatsCards";
import AddPatientForm from "@/components/AddPatientForm";
import PatientTable from "@/components/PatientTable";
import { Button } from "@/components/ui/button";
import { Stethoscope, Undo2, HeartPulse } from "lucide-react";
import { toast } from "sonner";

const Index = () => {
  const {
    waitingQueue,
    treatedList,
    addPatient,
    treatPatient,
    undoLastAction,
    history,
  } = usePatientManager();

  const handleTreat = () => {
    const err = treatPatient();
    if (err) toast.error(err);
    else toast.success("Patient treated successfully!");
  };

  const handleUndo = () => {
    const err = undoLastAction();
    if (err) toast.info(err);
    else toast.success("Last action undone.");
  };

  return (
    <div className="min-h-screen bg-background">
      {/* Header */}
      <header className="gradient-hero text-primary-foreground">
        <div className="container mx-auto px-4 py-8">
          <div className="flex items-center gap-3">
            <HeartPulse className="w-8 h-8" />
            <div>
              <h1 className="text-2xl md:text-3xl font-heading font-bold tracking-tight">
                Emergency Room Management
              </h1>
              <p className="text-primary-foreground/80 text-sm mt-0.5">
                Patient queue & treatment tracking system
              </p>
            </div>
          </div>
        </div>
      </header>

      <main className="container mx-auto px-4 py-6 space-y-6 -mt-1">
        {/* Stats */}
        <StatsCards
          waiting={waitingQueue.length}
          treated={treatedList.length}
          total={waitingQueue.length + treatedList.length}
        />

        {/* Actions + Form */}
        <div className="grid grid-cols-1 lg:grid-cols-3 gap-6">
          <div className="lg:col-span-1 space-y-4">
            <AddPatientForm onAdd={addPatient} />

            <div className="flex gap-3">
              <Button
                onClick={handleTreat}
                className="flex-1"
                disabled={waitingQueue.length === 0}
              >
                <Stethoscope className="w-4 h-4 mr-2" />
                Treat Next
              </Button>
              <Button
                onClick={handleUndo}
                variant="outline"
                disabled={history.length === 0}
              >
                <Undo2 className="w-4 h-4 mr-1" />
                Undo
              </Button>
            </div>
          </div>

          {/* Tables */}
          <div className="lg:col-span-2 space-y-6">
            <PatientTable patients={waitingQueue} type="waiting" />
            <PatientTable patients={treatedList} type="treated" />
          </div>
        </div>
      </main>
    </div>
  );
};

export default Index;
