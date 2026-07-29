class Kampfjet:
    def __init__(self, name, max_geschwindigkeit, max_treibstoff, munition=20):
        self.name = name
        self.max_geschwindigkeit = max_geschwindigkeit
        self.max_treibstoff = max_treibstoff
        self.treibstoff = max_treibstoff
        self.munition = munition
        self.geschwindigkeit = 0
        self.hoehe = 0
        self.gestartet = False

    def start(self):
        if self.treibstoff <= 0:
            print(f"{self.name}: Kein Treibstoff, Start nicht möglich.")
            return
        self.gestartet = True
        self.hoehe = 1000
        print(f"{self.name} ist gestartet.")

    def landen(self):
        self.gestartet = False
        self.geschwindigkeit = 0
        self.hoehe = 0
        print(f"{self.name} ist gelandet.")

    def beschleunigen(self, delta):
        if not self.gestartet:
            print(f"{self.name}: Kann nur im Flug beschleunigen.")
            return
        self.geschwindigkeit = min(self.geschwindigkeit + delta, self.max_geschwindigkeit)
        self._treibstoff_verbrauchen(delta * 0.5)
        print(f"{self.name} fliegt jetzt {self.geschwindigkeit} km/h.")

    def steigen(self, delta):
        if not self.gestartet:
            print(f"{self.name}: Kann nur im Flug steigen.")
            return
        self.hoehe += delta
        self._treibstoff_verbrauchen(delta * 0.1)
        print(f"{self.name} ist jetzt auf {self.hoehe} m Höhe.")

    def feuern(self):
        if self.munition <= 0:
            print(f"{self.name}: Keine Munition mehr!")
            return
        self.munition -= 1
        print(f"{self.name} feuert! Munition übrig: {self.munition}")

    def _treibstoff_verbrauchen(self, menge):
        self.treibstoff = max(0, self.treibstoff - menge)
        if self.treibstoff == 0:
            print(f"{self.name}: Treibstoff ist leer!")

    def status(self):
        print(
            f"--- {self.name} ---\n"
            f"Geschwindigkeit: {self.geschwindigkeit}/{self.max_geschwindigkeit} km/h\n"
            f"Höhe: {self.hoehe} m\n"
            f"Treibstoff: {self.treibstoff:.1f}/{self.max_treibstoff}\n"
            f"Munition: {self.munition}\n"
            f"Status: {'in der Luft' if self.gestartet else 'am Boden'}"
        )


if __name__ == "__main__":
    jet = Kampfjet("Eurofighter", max_geschwindigkeit=2400, max_treibstoff=100)
    jet.start()
    jet.beschleunigen(800)
    jet.steigen(5000)
    jet.feuern()
    jet.status()
    jet.landen()
