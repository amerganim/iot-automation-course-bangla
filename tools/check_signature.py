"""Check a signed message from Lab 4.2.

Example:
  python check_signature.py --key practice-key-change-me --message "1;pump=on" --signature 5d0c...
Without --signature it prints the correct signature.
"""
import argparse
import hashlib
import hmac


def sign(key, message):
    return hmac.new(key.encode(), message.encode(), hashlib.sha256).hexdigest()


def is_good(key, message, signature):
    return hmac.compare_digest(sign(key, message), signature.strip().lower())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--key", required=True)
    parser.add_argument("--message", required=True)
    parser.add_argument("--signature")
    args = parser.parse_args()

    if args.signature is None:
        print(sign(args.key, args.message))
    elif is_good(args.key, args.message, args.signature):
        print("GOOD: the message is real.")
    else:
        print("BAD: the message was changed, or the key is different.")
