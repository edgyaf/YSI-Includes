# y_stringise

Similar to `#`, but more complete in that it handles brackets, commas, and more.  Note that the brackets it handles must be matched.  It is also different to `#` in other ways - quotes are converted to `` ` ``, concatenation is not allowed, and te output is enclosed in `"`s:

| Input                | Output      |
| -------------------- | ----------- |
| `#A "B"`             | `"AB"`      |
| `STRINGISE__(A)"B"`  | `<invalid>` |
| `STRINGISE__(A "B")` | ``"A`B`"``  |

Strings can contain `!`, `'`, and `(`, up to a point.  If you get `expected token: "-string end-"` from a string with
more than three `!`s, several different special characters, or an unmatched `[` or `{`, store it in a variable first:

```pawn
new const EXPECTED[] = "One! Two! Three! Four!";
ASSERT_SAME(str, EXPECTED);
```

## YSI

For general YSI information, see the following links:

* [Installation](../installation.md)
* [Troubleshooting](../troubleshooting.md)

## Documentation

* [Quick Start](y_stringise/quick-start.md) - One very simple example of getting started with this library.
* [Features](y_stringise/features.md) - More features and examples.
* [FAQs](y_stringise/faqs.md) - Frequently Asked Questions, including errors and solutions.
* [API](y_stringise/api.md) - Full list of all functions and their meaning.
* [Internal](y_stringise/internal.md) - Internal developer documentation for the system.

## External Links

These are links to external documentation and tutorials; both first- and third-party.  Note that these may be incomplete, obsolete, or otherwise inaccurate.

