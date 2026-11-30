class Plant:
    def __init__(self, name: str, height: float, ages: int) -> None:
        self.name: str = name
        self.height: float = height
        self.ages: int = ages
        print("Created: ", end="")
        self.show()

    def show(self) -> None:
        print(f'{self.name}: {self.height}cm, {self.ages} days old')

    def grow(self) -> None:
        self.height = round(self.height + 0.8, 1)

    def age(self) -> None:
        self.ages += 1


def main() -> None:
    print('=== Plant Factory Output ===')
    rose = Plant('Rose', 25.0, 30)
    oak = Plant('Oak', 200.0, 365)
    cactus = Plant('Cactus', 5.0, 90)
    sunflower = Plant('Sunflower', 80.0, 45)
    fern = Plant('Fern', 15.0, 120)


if __name__ == '__main__':
    main()
