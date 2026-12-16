from dataclasses import dataclass, field
from typing import List, Optional, Any


@dataclass
class Node:
    pass


@dataclass
class Program(Node):
    statements: List[Node] = field(default_factory=list)


@dataclass
class Block(Node):
    statements: List[Node] = field(default_factory=list)


@dataclass
class VarDecl(Node):
    name: str
    init: Optional[Node] = None


@dataclass
class Assign(Node):
    name: str
    value: Node


@dataclass
class IfStmt(Node):
    condition: Node
    then_branch: Node
    else_branch: Optional[Node] = None


@dataclass
class WhileStmt(Node):
    condition: Node
    body: Node


@dataclass
class PrintStmt(Node):
    expr: Node


@dataclass
class BinOp(Node):
    left: Node
    op: str
    right: Node


@dataclass
class UnaryOp(Node):
    op: str
    operand: Node


@dataclass
class Literal(Node):
    value: Any


@dataclass
class Var(Node):
    name: str
