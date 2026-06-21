# Circuit Simulator

Logica circuit simulator in C++17 voor de HBO-ICT practica opdracht.

## Projectstructuur

```
circuit_simulator/
├── include/
│   ├── Node.h            # Abstract base class (Composite)
│   ├── NodeTypes.h       # InputHigh, InputLow, GateNode, ProbeNode
│   ├── LogicStrategy.h   # Strategy pattern: AND, OR, NOT, NAND, NOR, XOR
│   ├── NodeFactory.h     # Factory pattern: maakt nodes vanuit descriptor string
│   ├── Circuit.h         # Adjacency list + simulatie
│   └── Parser.h          # Leest input-file (Bijlage B formaat)
├── src/
│   └── main.cpp
├── .vscode/
│   ├── tasks.json        # Build taak (Ctrl+Shift+B)
│   ├── launch.json       # Debug configuratie (F5)
│   └── c_cpp_properties.json
├── full_adder.txt        # Voorbeeldinput: full-adder circuit
└── README.md
```

## Gebruikte design patterns

| Pattern | Waar | Waarom |
|---|---|---|
| **Composite** | `Node` + subklassen | Uniform interface voor alle node-types |
| **Strategy** | `LogicStrategy` + implementaties | Poort-logica inwisselbaar zonder if-ketens |
| **Factory** | `NodeFactory::create()` | Parser hoeft niets te weten over node-types |
| **Chain of Responsibility** | `Circuit::simulate()` + `evaluate()` | Nodes berekenen waarde pas als inputs klaar zijn |

## Bouwen en uitvoeren

### VS Code
1. Open de map `circuit_simulator/` in VS Code
2. Installeer de extensie **C/C++** (Microsoft)
3. Bouwen: `Ctrl+Shift+B`
4. Debuggen: `F5`

### Terminal
```bash
g++ -std=c++17 -Wall -I include src/main.cpp -o circuit_simulator
./circuit_simulator full_adder.txt
```

### Verwachte uitvoer (full-adder met A=1, B=0, Cin=1)
```
Logica simulator versie 0.14 build 1.

Output for all probe nodes:
Probe 'Sum' = 0
Probe 'Cout' = 1

...bye
```

## Input-file formaat (Bijlage B)

```
# Node sectie
A:      INPUT_HIGH;
NODE1:  XOR;
Sum:    PROBE;

# Edge sectie
A:      NODE1,NODE2;
NODE1:  Sum;
```
