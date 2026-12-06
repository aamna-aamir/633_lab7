
# 2.1

# 2.2

# 3.1 Access Control Lists Authorization Program

# 3.2 RBAC Authorization Program

## How to Compile and Run

Navigate to the src folder containing `rbac.c`, then compile and run via:

   ```bash
   gcc rbac.c -o rbac
   ./rbac
   ```

## How to Test

The program automatically assigns users to roles and displays the access control matrix.

When prompted:
- Enter `1` to check access permissions.
- Enter `2` to quit.

To test an access request, enter the user ID, file ID, and requested permission.

**Input format:**
```text
user_id file_id access_right
```

### Example Test Cases

| User ID | File ID | Requested Access | Expected Result |
|---|---|---|---|
| 1 (Sales) | 1 | `r` | Granted |
| 1 (Sales) | 2 | `w` | Denied |
| 3 (Technical) | 4 | `r` | Granted |
| 5 (Manager) | 1 | `rwx` | Granted |

### Example Output

```text
1=check  2=quit: 1
user file access: 1 1 r
Your 'r' access request to the file '1' is granted
```

## Access Permissions

- `r` = Read
- `w` = Write
- `x` = Execute
- `rwx` = All permissions

