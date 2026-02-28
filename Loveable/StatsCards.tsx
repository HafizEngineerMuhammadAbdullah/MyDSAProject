import { Users, Clock, CheckCircle, Activity } from "lucide-react";

interface StatsCardsProps {
  waiting: number;
  treated: number;
  total: number;
}

const StatsCards = ({ waiting, treated, total }: StatsCardsProps) => {
  const cards = [
    {
      label: "Total Patients",
      value: total,
      icon: Users,
      color: "bg-primary/10 text-primary",
    },
    {
      label: "Waiting",
      value: waiting,
      icon: Clock,
      color: "bg-warning/10 text-warning",
    },
    {
      label: "Treated",
      value: treated,
      icon: CheckCircle,
      color: "bg-success/10 text-success",
    },
    {
      label: "Treatment Rate",
      value: total > 0 ? `${Math.round((treated / total) * 100)}%` : "0%",
      icon: Activity,
      color: "bg-info/10 text-info",
    },
  ];

  return (
    <div className="grid grid-cols-2 lg:grid-cols-4 gap-4">
      {cards.map((card) => (
        <div
          key={card.label}
          className="bg-card rounded-xl p-5 shadow-card border border-border/50 flex items-center gap-4"
        >
          <div className={`rounded-lg p-3 ${card.color}`}>
            <card.icon className="w-5 h-5" />
          </div>
          <div>
            <p className="text-sm text-muted-foreground">{card.label}</p>
            <p className="text-2xl font-heading font-bold text-card-foreground">
              {card.value}
            </p>
          </div>
        </div>
      ))}
    </div>
  );
};

export default StatsCards;
