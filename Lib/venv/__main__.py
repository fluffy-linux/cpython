import sys
from . import main

rc = 1
try:
    main()
    rc = 0
except Exception as e:
    # As a traceback says it, which names a missing module's package.
    from traceback import TracebackException
    print('Error:', TracebackException.from_exception(e), file=sys.stderr)
sys.exit(rc)
