class Plant:
    def __init__(self, name: str, height: float, ages: int) -> None:
        self._name: str = name
        self._height: float = height
        self._ages: int = ages
        if (height < 0 or ages < 0):
            print(f"{self._name}: Error, negative value passed, the value set to 0")
            if (self._height < 0):
                self._height: float = 0
            if (self._ages < 0):
                self._ages: int = 0
        else:
            print("Plant created: ", end="")
            self.show()

    def show(self) -> None:
        print(f'{self._name}: {self._height}cm, {self._ages} days old')

    def grow(self) -> None:
        self._height = round(self._height + 0.8, 1)

    def age(self) -> None:
        self._ages += 1

    def set_height(self, height: float) -> None:
        if (height < 0):
            print(f"{self._name}: Error, height can't be negative")
            print("Height update rejected")
        else:
            self._height = height
            print(f"Height updated: {round(self._height)}cm")

    def set_age(self, ages: int) -> None:
        if (ages < 0):
            print(f"{self._name}: Error, age can't be negative")
            print("Age update rejected")
        else:
            self._ages = ages
            print(f"Age updated: {self._ages} days")

    def get_height(self) -> float:
        return self._height

    def get_age(self) -> int:
        return self._ages


def main() -> None:
    print('=== Garden Security System ===')
    rose = Plant('Rose', 15.0, 10)
    print()
    rose.set_height(25.0)
    rose.set_age(30)
    print()
    rose.set_height(-1)
    rose.set_age(-1)
    print()
    print("Current state: ", end="")
    rose.show()


if __name__ == '__main__':
    main()
