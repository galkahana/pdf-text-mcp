/**
 * Text Direction Detection Module
 *
 * Public API: Only DetectTextDirection() is exposed.
 * All other functions and structures are internal implementation details.
 */

#ifndef TEXT_DIRECTION_DETECTION_H
#define TEXT_DIRECTION_DETECTION_H

#include "TextExtraction.h"

// ============================================================================
// DIRECTION RESULT CODES
// ============================================================================

#define DIRECTION_LTR 0
#define DIRECTION_RTL 1

namespace PdfParser {

/**
 * Determines whether a PDF document is LTR or RTL by combining two signals:
 *
 * 1. Alignment signal (70% weight):
 *    Text placements are grouped into lines per page. For each page, the
 *    variance of left-edge and right-edge positions is compared. A tighter
 *    left margin (low left variance) votes LTR; a tighter right margin votes
 *    RTL. Pages where both margins have similar variance abstain. The final
 *    alignment confidence is the ratio of RTL votes to total votes.
 *
 * 2. Content signal (30% weight):
 *    All text is scanned for Unicode script codepoints. Hebrew, Arabic,
 *    Syriac, and Thaana count as RTL; Latin, Cyrillic, and Greek count as
 *    LTR. Neutral characters (digits, punctuation) are ignored. The content
 *    confidence is the proportion of RTL characters among all directional
 *    characters.
 *
 * Both signals produce a 0.0–1.0 confidence toward RTL (0.5 = neutral).
 * The weighted sum is compared against RTL_DECISION_THRESHOLD to decide.
 *
 * @param textsForPages Text placements for all pages from TextExtraction
 * @return DIRECTION_LTR (0) or DIRECTION_RTL (1)
 */
int DetectTextDirection(const ParsedTextPlacementListList& textsForPages);

} // namespace PdfParser

#endif // TEXT_DIRECTION_DETECTION_H
