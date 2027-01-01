#!/usr/bin/env python3
# Command & Conquer Generals(tm)
# Command & Conquer Generals Zero Hour(tm)
# The Battle for Middle-earth(tm)
# Copyright 2026 Stephan Vedder
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.

"""Writes the Flash movie of Common/Tests/apt_test.cpp. AptTest.apt and AptTest.const are made from it:

    python AptTest.py AptTest.swf
    swf2apt AptTest.swf --ptr-size 4 --no-aux
"""

import struct
import sys

WIDTH, HEIGHT, FPS = 1024, 768, 30
TWIPS = 20

SHAPE, BOX = 1, 2


class Bits:
    def __init__(self):
        self.bits = ""

    def unsigned(self, value, count):
        self.bits += format(value, "0%db" % count) if count else ""
        return self

    def signed(self, value, count):
        return self.unsigned(value & ((1 << count) - 1), count)

    def bytes(self):
        bits = self.bits + "0" * (-len(self.bits) % 8)
        return bytes(int(bits[i:i + 8], 2) for i in range(0, len(bits), 8))


def rect(x0, x1, y0, y1):
    bits = Bits().unsigned(17, 5)
    for value in (x0, x1, y0, y1):
        bits.signed(value * TWIPS, 17)
    return bits.bytes()


def matrix(x, y):
    return Bits().unsigned(0, 2).unsigned(17, 5).signed(x * TWIPS, 17).signed(y * TWIPS, 17).bytes()


def tag(code, data=b""):
    if len(data) < 63:
        return struct.pack("<H", code << 6 | len(data)) + data
    return struct.pack("<HI", code << 6 | 63, len(data)) + data


def text(value):
    return value.encode("ascii") + b"\0"


# The script, as the instructions of the Flash player.
def push(*values):
    data = b""
    for value in values:
        if isinstance(value, str):
            data += b"\0" + text(value)
        elif isinstance(value, bool):
            data += b"\5" + bytes([value])
        else:
            data += b"\7" + struct.pack("<i", value)
    return b"\x96" + struct.pack("<H", len(data)) + data


GET_VARIABLE, SET_VARIABLE = b"\x1c", b"\x1d"
GET_MEMBER, SET_MEMBER = b"\x4e", b"\x4f"
DELETE, DELETE_NAME = b"\x3a", b"\x3b"
NEW_OBJECT, INIT_OBJECT, CALL_METHOD = b"\x40", b"\x43", b"\x52"
TYPE_OF, RETURN, POP, STOP = b"\x44", b"\x3e", b"\x17", b"\x07"


def get(path):
    names = path.split(".")
    return push(names[0]) + GET_VARIABLE + b"".join(push(name) + GET_MEMBER for name in names[1:])


def put(path, value):
    owner, _, name = path.rpartition(".")
    if owner:
        return get(owner) + push(name) + value + SET_MEMBER
    return push(name) + value + SET_VARIABLE


def new(name):
    return push(0, name) + NEW_OBJECT


def call(path, *arguments):
    owner, _, name = path.rpartition(".")
    return b"".join(reversed(arguments)) + push(len(arguments)) + get(owner) + push(name) + CALL_METHOD


def function(name, body):
    header = text(name) + struct.pack("<H", 0) + struct.pack("<H", len(body))
    return b"\x9b" + struct.pack("<H", len(header)) + header + body


def command(name, parameters):
    data = text("FSCommand:" + name) + text(parameters)
    return b"\x83" + struct.pack("<H", len(data)) + data


SCRIPT = b"".join([
    put("_global.helper", function("", push("global") + RETURN)),

    # BFME also looks in _global for the methods of an object.
    function("callsGlobalMethod", put("object", new("Object")) + call("object.helper") + RETURN),

    # "delete" follows a path, also to the variables of _global.
    function("deletesGlobalVariable",
             put("_global.victim", push("alive")) + push("_global.victim") + DELETE_NAME + POP
             + get("_global.victim") + TYPE_OF + RETURN),
    function("deletesMember",
             put("object", new("Object")) + put("object.inner", new("Object")) + put("object.inner.member", push("alive"))
             + get("object") + push("inner.member") + DELETE + POP + get("object.inner.member") + TYPE_OF + RETURN),

    # The names of built-in objects win over members with the same name.
    function("prefersBuiltInObjects",
             put("object", new("Object")) + put("object.Math", push("own")) + call("object.Math.abs", push(-3)) + RETURN),

    # A path without a name at its end is the object.
    function("findsObjectOfPath", push("/box:") + GET_VARIABLE + push("_x") + GET_MEMBER + RETURN),

    function("readsDate", put("date", new("Date")) + call("date.getFullYear") + RETURN),
    function("readsStage", get("Stage.width") + RETURN),
    function("cutsString", put("string", push("Middle-earth")) + call("string.substr", push(7), push(5)) + RETURN),

    # The parts of a colour go from 0 to 255.
    function("coloursBox",
             push("color", "box") + GET_VARIABLE + push(1, "Color") + NEW_OBJECT + SET_VARIABLE
             + call("color.setTransform",
                    push("ra", 255, "rb", 0, "ga", 51, "gb", 0, "ba", 0, "bb", 0, "aa", 255, "ab", 0, 8) + INIT_OBJECT)
             + POP + push("") + RETURN),
    function("writesText",
             call("_root.createTextField", push("label"), push(5), push(300), push(20), push(200), push(30)) + POP
             + put("label.text", push("There")) + get("label.text") + RETURN),

    # A click on the box is a command for the game.
    put("box.onRelease", function("", command("Clicked", "box") + push("") + RETURN)),
])


def shape():
    """A rectangle of 100 x 50."""
    bits = Bits().unsigned(1, 4).unsigned(0, 4)
    # Move to 0, 0 and select the fill for the right side of the lines.
    bits.unsigned(0, 1).unsigned(0b00101, 5).unsigned(1, 5).signed(0, 1).signed(0, 1).unsigned(1, 1)
    for dx, dy in ((100, 0), (0, 50), (-100, 0), (0, -50)):
        bits.unsigned(0b11, 2).unsigned(13 - 2, 4).unsigned(1, 1).signed(dx * TWIPS, 13).signed(dy * TWIPS, 13)
    bits.unsigned(0, 6)
    return (struct.pack("<H", SHAPE) + rect(0, 100, 0, 50)
            + b"\1" + b"\0" + b"\xff\x00\x00" + b"\0" + bits.bytes())


def place(character, depth, x, y, name):
    return tag(26, struct.pack("<BHH", 0x02 | 0x04 | 0x20, depth, character) + matrix(x, y) + text(name))


def move(depth, x, y):
    return tag(26, struct.pack("<BH", 0x01 | 0x04, depth) + matrix(x, y))


def sprite(character, tags):
    return tag(39, struct.pack("<HH", character, 1) + tags + tag(1) + tag(0))


def movie():
    tags = [
        tag(9, b"\x00\x00\x00"),
        tag(2, shape()),
        sprite(BOX, tag(26, struct.pack("<BHH", 0x02 | 0x04, 1, SHAPE) + matrix(0, 0))),
        place(BOX, 1, 10, 20, "box"),
        tag(12, SCRIPT + b"\0"),
        tag(1),
        move(1, 30, 20),
        tag(12, STOP + b"\0"),
        tag(1),
        tag(0),
    ]
    body = rect(0, WIDTH, 0, HEIGHT) + struct.pack("<HH", FPS << 8, 2) + b"".join(tags)
    return b"FWS\x06" + struct.pack("<I", len(body) + 8) + body


if __name__ == "__main__":
    with open(sys.argv[1], "wb") as file:
        file.write(movie())
