import vhjson

json_string = r"""{
  "string": "Hello, world!",
  "escaped_string": "Line1\nLine2\tTabbed\"Quote\"\\Backslash\/Slash",
  "unicode_string": "Unicode test: \u0041\u00DF\u6771\uD834\uDD1E",
  "integer": 42,
  "negative_integer": -7,
  "float": 3.14159,
  "negative_float": -0.25,
  "exponent_positive": 1e10,
  "exponent_negative": -2.5e-3,
  "true_value": true,
  "false_value": false,
  "null_value": null,
  "empty_object": {},
  "empty_array": [],
  "array": [
    1,
    2.5,
    "text",
    true,
    false,
    null,
    {
      "nested_key": "nested_value",
      "nested_array": [1, 2, 3]
    }
  ],
  "object": {
    "level1": {
      "level2": {
        "level3": "deep value"
      }
    }
  }
}"""

parsed_string = vhjson.parse(json_string)

print(parsed_string)
