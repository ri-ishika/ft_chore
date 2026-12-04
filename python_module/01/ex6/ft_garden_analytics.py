class Plant:
    def __init__(self, name: str, height: float, ages: int) -> None:
        self._name: str = name
        self._height: float = height
        self._ages: int = ages
        if (height < 0 or ages < 0):
            print(f'{self._name}: Error, negative value passed, the value set to 0')
            if (self._height < 0):
                self._height: float = 0
            if (self._ages < 0):
                self._ages: int = 0

    @staticmethod
    def is_year_old(ages: int) -> bool:
        return ages >= 365

    @classmethod
    def create_anonymous(cls, name: str, height: float, ages: int) -> Plant:
        if (height < 0):
            height = 0
        if (ages < 0):
            ages = 0
        return Plant('Anonymous', height, ages)

    def show(self) -> None:
        print(f'{self._name}: {self._height}cm, {self._ages} days old')

    def grow(self) -> None:
        self._height = round(self._height + 0.8, 1)

    def age(self) -> None:
        self._ages += 1

    def set_height(self, height: float) -> None:
        if (height < 0):
            print(f"{self._name}: Error, height can't be negative")
            print('Height update rejected')
        else:
            self._height = height
            print(f'Height updated: {round(self._height)}cm')

    def set_age(self, ages: int) -> None:
        if (ages < 0):
            print(f"{self._name}: Error, age can't be negative")
            print('Age update rejected')
        else:
            self._ages = ages
            print(f'Age updated: {self._ages} days')

    def get_height(self) -> float:
        return self._height

    def get_age(self) -> int:
        return self._ages


class Flower(Plant):
    def __init__(self, name: str, height: float, ages: int, color: str) -> None:
        super().__init__(name, height, ages)
        self._color: str = color
        self._bloom: bool = False
        self.show()

    def show(self) -> None:
        super().show()
        print(f' Color: {self._color}')
        if (self._bloom):
            print(f' {self._name} is blooming beautifully!')
        else:
            print(f' {self._name} has not bloomed yet')

    def bloom(self) -> None:
        print(f'[asking the {self._name.lower()} to bloom]')
        self._bloom = True


class Tree(Plant):
    def __init__(self, name: str, height: float, ages: int, trunk_diameter: float) -> None:
        super().__init__(name, height, ages)
        self._trunk_diameter = trunk_diameter
        self.show()

    def show(self) -> None:
        super().show()
        print(f' Trunk diameter: {self._trunk_diameter}cm')

    def produce_shade(self) -> None:
        print(f'[asking the {self._name.lower()} to produce shade]')
        print(f'Tree {self._name} now produces a shade of {self._height}cm long', end='')
        print(f' and {self._trunk_diameter}cm wide.')


class Vegetable(Plant):
    def __init__(self, name: str, height: float, ages: int, harvest_season: str) -> None:
        super().__init__(name, height, ages)
        self._harvest_season = harvest_season
        self._nutritional_value = 0
        self.show()

    def show(self) -> None:
        super().show()
        print(f' Harvest season: {self._harvest_season}')
        print(f' Nutritional value: {self._nutritional_value}')

    def grow_and_age(self, days: int) -> None:
        print(f'[make {self._name.lower()} grow and age for {days} days]')
        self._height = self._height + days * 1.6
        self._nutritional_value = self._nutritional_value + days
        self._ages += + days

def main() -> None:
    print('=== Garden statistics ===')
    print('=== Check year-old')
    
    print('=== Flower')
    rose = Flower('Rose', 15.0, 10, 'red')
    rose.bloom()
    rose.show()
    print()
    print('=== Tree')
    oak = Tree('Oak', 200.0, 365, 5.0)
    oak.produce_shade()
    print()
    print('=== Vegetable')
    tomato = Vegetable('Tomato', 5.0, 10, 'April')
    tomato.grow_and_age(20)
    tomato.show()


if __name__ == '__main__':
    main()
