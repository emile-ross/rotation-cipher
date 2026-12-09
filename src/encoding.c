#include "header.h"

#include <stdint.h>
#include <string.h>
#include <stdlib.h>

Bool bound(const char c, const int lb, const int charset);

/* init_char is the first char in the charset, charset is the number of characters
 * in the charset, cipher is the size of the shift */
void rotate(char **dst, char *src, const size_t len, char *init_char, uint8_t charset, int8_t cipher)
{
	size_t num_charsets = strlen(init_char);
	int c = 0;
	size_t i = 0;	/* used as an iterator */
	size_t j = 0;	/* used as an iterator */

	if (*(dst) == NULL)
	{
		*(dst) = smalloc(len + 1);
	}

	for (i = 0; i < len; i++)
	{
		(*dst)[i] = src[i];
		for (j = 0; j < num_charsets; j++)
		{
			c = '\0';
			if (bound(src[i], init_char[j], charset))
			{
				c = src[i] - init_char[j];
				c = ((c + cipher) % charset + charset) % charset;
				(*dst)[i] = (char)(c + init_char[j]);
				break;
			}
		}
	}
	(*dst)[i] = '\0';

}

Bool bound(const char c, const int lb, const int charset)
{
	/* the c char is within the bounds */
	if (c >= lb && c < (lb + charset))
	{
		return True;
	}
	return False;
}

void decipher(char **dst, char *src, size_t *length, cipher_type cipher)
{
	switch (cipher)
	{
	case ROT_47:
		rotate(dst, src, *length, "!", 48, -23);
		break;
	case ROT_48:
		rotate(dst, src, *length, "!", 48, -24);
		break;
	case ROT_1:
		rotate(dst, src, *length, "aA", 26, 1);
		break;
	case ROT_24:
		rotate(dst, src, *length, "aA", 26, 24);
		break;
	case ROT_13:
		rotate(dst, src, *length, "aA", 26, 13);
		break;
	case BASE_64: {
		*dst = (char*)base64_decode((unsigned char *)src, *length, length);
		break;
	}
	case RSA:
		fprintf(stderr, "RSA is not supported. yet...\n");
		break;
	
	/* TODO handle these ciphers */
	case ALPHA_NUM:
	{
		uint32_t i = 0;
		/* check for memory leak */
		*dst = smalloc(*length);
		snprintf(*dst, (*length + 1), "%s", src);
		for (i = 0; i < *length;)
		{
			if (*(dst[i]))
			{
				printf("%s\n", (char*)(dst + i));
			}
		}
	}
	break;
	case HEX:
		fprintf(stderr, "Unsupported cipher type\n");
		break;
	case previous_cipher:
		/* logic error (should never be triggered) */
		fprintf(stderr, "Invalid cipher_type in decipher() fn\nprevious_cipher should be handled in main.c\n");
		break;
	case undefined:
	default:
		break;
	}
}

void to_cipher(char **dst, char *src, size_t *length, cipher_type cipher)
{
	switch (cipher)
	{
		case ROT_47:
			rotate(dst, src, *length, "!", 48, 23);
			break;
		case ROT_48:
			rotate(dst, src, *length, "!", 48, 24);
			break;
		case ROT_1:
			rotate(dst, src, *length, "aA", 26, -1);
			break;
		case ROT_24:
			rotate(dst, src, *length, "aA", 26, -24);
			break;
		case ROT_13:
			rotate(dst, src, *length, "aA", 26, -13);
			break;
		case BASE_64: {
			*dst = (char*)base64_encode((unsigned char *)src, *length, length);
			break;
		}
		case ALPHA_NUM:
		{
		}
		case HEX:
		{
			      /* TODO handle these ciphers */
		}
		case RSA:
			fprintf(stderr, "RSA is not supported. yet...\n");
			break;

		case previous_cipher:
			/* logic error (should never be triggered) */
			fprintf(stderr, "Invalid cipher_type in to_cipher() fn\nprevious_cipher should be handled in main.c\n");
			fprintf(stderr, "This is like trying to undo undo\n");
			break;
		case undefined:
		default:
			break;
	}
}
