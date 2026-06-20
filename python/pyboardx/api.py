class LED:
    """Declarative LED component used by PyBoardX source programs."""

    def __init__(self, pin: int) -> None:
        self.pin = int(pin)

    def on(self) -> None:
        return None

    def off(self) -> None:
        return None


class Button:
    """Declarative button component used by PyBoardX source programs."""

    def __init__(self, pin: int) -> None:
        self.pin = int(pin)

    def is_pressed(self) -> bool:
        return False
